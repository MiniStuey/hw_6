#ifndef JOIN_H
#define JOIN_H

#include <vector>
#include <string>
#include <algorithm>
using namespace std;
#include "Record.h"
#include "Operator.h"
#include "FileReader.h"

class Join : public Operator {
  	private:

	Operator *input1 = nullptr;
	Operator *input2 = nullptr;
	FileReader fr1;
	FileReader fr2;
	string attr1;
	string attr2;
	int inRecordIndex = 0;
	int outRecordIndex = 0;
	vector<Record> inPage1;
	vector<Record> inPage2;

	public:

		Join(string fileName1, string fileName2, string att1, string att2) {
			fr1 = FileReader(fileName1);
			fr2 = FileReader(fileName2);
			input1 = &fr1;
			input2 = &fr2;
			attr1 = att1;
			attr2 = att2;
		}
		
		Join(string fileName1, Operator *op, string att1, string att2) {
			fr1 = FileReader(fileName1);
			input1 = &fr1;
			input2 = op;
			attr1 = att1;
			attr2 = att2;
		}
		
		Join(Operator *op, string fileName2, string att1, string att2) {
			fr2 = FileReader(fileName2);
			input1 = op;
			input2 = &fr2;
			attr1 = att1;
			attr2 = att2;
		}
		
		Join(Operator *op1, Operator *op2, string att1, string att2) {
			input1 = op1;
			input2 = op2;
			attr1 = att1;
			attr2 = att2;
		}
		
		Record joinRecords(Record r1, Record r2, string attr1, string attr2) {
			Record newR;

			for (Attribute a : r1.getAttributes()) {
				newR.addAttribute(a);
			}
			for (Attribute a : r2.getAttributes()) {
				if (r2.getAttribute(a.name).name == a.name && r2.getAttribute(a.name).value == r1.getAttribute(attr1).value) {
					//Do nothing, we don't want a duplicate attribute in the new record
				}
				else if (a.name != attr2) {
					newR.addAttribute(a);
				}
			}
			return newR;
		}

		bool compare(Record r1, Record r2, string attr1, string attr2) {
			Attribute a1 = r1.getAttribute(attr1);
			Attribute a2 = r2.getAttribute(attr2);
			//Test code vvv
			cout << "Comparing: " << a1.value << " and " << a2.value << endl;
			//Test code ^^^
			if (a1.name == "" || a2.name == "") {
				return false;
			}
			return a1.value == a2.value;
		}

		void open() {
			if (input1 != nullptr) {
				input1->open();
			}
			if (input2 != nullptr) {
				input2->open();
			}

			inRecordIndex = 0;
			outRecordIndex = 0;

			//initialize the first pages of both inputs
			inPage1 = input1->next();
			inPage2 = input2->next();
		}


		vector<Record> next() {
			vector<Record> outPage;

			//check if the next page is empty, if it is, we need to return an empty page
			if (inPage1.size() == 0) {
				return outPage;
			}

			//While not full
			while(outPage.size() < pageSize) {
				//while we still have records in the outer page, we need to iterate through the inner page and compare the records
				while (outRecordIndex < inPage1.size()) {
					Record r1 = inPage1[outRecordIndex];
					//while we still have records in the inner page, we need to compare the records
					while (inRecordIndex < inPage2.size()) {
						Record r2 = inPage2[inRecordIndex];
						//it can never reach here with a full page, so I am safe to add a record;
						if (compare(r1, r2, attr1, attr2)) {
							outPage.push_back(joinRecords(r1, r2, attr1, attr2));
						}
						//increment the inner record index
						inRecordIndex++;
						
						if (outPage.size() >= pageSize) {
							//if we are full, we need to return the page
							return outPage;
						}
					}

					//We are not full, we need to check if we are at the end of the page;
					if (inRecordIndex >= inPage2.size()) {

							//no need for a conditional check here because the higher if guarantees it.
							//increment the page index for the inner loop and reset the record index for the inner loop
							inPage2 = input2->next();
							inRecordIndex = 0;

							//we are out of pages in the inner loop, we need to increment the outer record index and reset the inner page index
							if (inPage2.size() == 0) {
								outRecordIndex++;
								input2->close();
								input2->open();
								inPage2 = input2->next();
							}

							//check if we are at the end of the outer page, then we increment the page index
							if (outRecordIndex >= inPage1.size()) {
								inPage1 = input1->next();
								outRecordIndex = 0;
							}

							//check if we are at the end of the outer page's index and return;
							if (inPage1.size() == 0) {
								return outPage;
							}
						}
					}
				}
				return outPage;
			}

		void close() {
			if (input1 != nullptr) {
				input1->close();
			}
			if (input2 != nullptr) {
				input2->close();
			}
		}
};
		
#endif
