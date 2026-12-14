#ifndef JOIN_H
#define JOIN_H

#include <vector>
#include <string>
using namespace std;
#include "Record.h"
#include "Operator.h"
#include "FileReader.h"
#include "FileWriter.h"

class Join : public Operator {
  	private:

	Operator *input1 = nullptr;
	Operator *input2 = nullptr;
	FileReader fr1;
	FileReader fr2;
	FileWriter fw = FileWriter("tempJoinOutput.txt");
	string attr1;
	string attr2;
	int inRecordIndex = 0;
	int outRecordIndex = 0;
	vector<Record> inPage1;
	vector<Record> inPage2;
	bool needsMaterializationL = false;
	bool needsMaterializationR = false;
	bool needsDoubleMaterialization = false;
	bool finishedWriting = false;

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
			//We need to materialize the Right input because we don't wanna do the right operator's tree multiple times
			needsMaterializationR = true;
		}
		
		Join(Operator *op, string fileName2, string att1, string att2) {
			fr2 = FileReader(fileName2);
			input1 = op;
			input2 = &fr2;
			attr1 = att1;
			attr2 = att2;
			//Same thing as the right, but for the left
			needsMaterializationL = true;
		}
		
		Join(Operator *op1, Operator *op2, string att1, string att2) {
			input1 = op1;
			input2 = op2;
			attr1 = att1;
			attr2 = att2;
			//This means we need to materialize both inputs
			needsDoubleMaterialization = true;
		}
		
		Record joinRecords(Record r1, Record r2, string attr1, string attr2) {
			Record newR;

			for (Attribute a : r1.getAttributes()) {
				newR.addAttribute(a);
			}
			for (Attribute a : r2.getAttributes()) {
				if ((newR.getAttribute(a.name)).name == "" && a.name != attr2) {
					newR.addAttribute(a);
				}
				/*else if (a.name != attr2) {
					newR.addAttribute(a);
				}*/
			}
			return newR;
		}

		bool compare(Record r1, Record r2, string attr1, string attr2) {
			Attribute a1 = r1.getAttribute(attr1);
			Attribute a2 = r2.getAttribute(attr2);
			/*Test code vvv
			cout << "Comparing: " << a1.value << " and " << a2.value << endl;
			  Test code ^^^*/
			if (a1.name == "" || a2.name == "") {
				return false;
			}
			//this code checks if the record passes the equality check
			return a1.value == a2.value;
		}

		void open() {
			if (input1 != nullptr) {
				//check if the input1 is acceptable
				input1->open();
			}
			if (input2 != nullptr) {
				//same as above but for input2
				input2->open();
			}

			inRecordIndex = 0;
			outRecordIndex = 0;

			if (needsMaterializationL) {

				//I open the filewriter here because this is the only place I need it open, so I close it here too.
				fw.open();

				vector<Record> page;
				page = input1->next();

				while (!page.empty()) {
					fw.writeLine(page);
					page = input1->next();
				}
				//^^this takes the input operator and writes it to a file so reading it a second time isn't as bad

				//I am done with both the writer and input
				input1->close();
				fw.close();

				//I need a temporary file here to store the data in
				fr1 = FileReader("tempJoinOutput.data");
				input1 = &fr1;
				input1->open();


				//I check to make sure the left is the smaller input for optimizing the join.
				/*if (fr1.getSize() > fr2.getSize()) {
					changeInput(input2, input1);
				}*/

			}

			else if (needsMaterializationR) {
				//this is essentially the same code as above, just for the right input instead of the left input
				fw.open();

				vector<Record> page;
				page = input2->next();

				while (!page.empty()) {
					fw.writeLine(page);
					page = input2->next();
				}

				input2->close();
				fw.close();

				fr2 = FileReader("tempJoinOutput.data");
				input2 = &fr2;
				input2->open();

				/*if (fr1.getSize() > fr2.getSize()) {
					changeInput(input2, input1);
				}*/
			}

			else if (needsDoubleMaterialization) {

				//I need to materialize both inputs, so I will write them to two different files and read them back in.
				fw = FileWriter("tempJoinOutput1.data");
				fw.open();
				vector<Record> page;
				page = input1->next();
				while (!page.empty()) {
					fw.writeLine(page);
					page = input1->next();
				}
				input1->close();
				fw.close();
				fr1 = FileReader("tempJoinOutput1.data");
				input1 = &fr1;
				input1->open();
				//This is the end of the first materialization, now we need to do the second one for the right input


				fw = FileWriter("tempJoinOutput2.data");
				fw.open();
				page = input2->next();
				while (!page.empty()) {
					fw.writeLine(page);
					page = input2->next();
				}
				input2->close();
				fw.close();
				fr2 = FileReader("tempJoinOutput2.data");
				input2 = &fr2;
				input2->open();

				//Couldn't figure this out in time
				/*if (fr1.getSize() > fr2.getSize()) {
					changeInput(input2, input1);
				}*/

				//I reuse fr1 and fr2 here because if we make it here, they would go unused anyway
			}

			inPage1 = input1->next();
			inPage2 = input2->next();
			//Initialize the inPage variables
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
							//if(std::ranges::contains(outPage, joinRecords(r1, r2, attr1, attr2) {
								//don't do nothin
							//}
							//else {
								outPage.push_back(joinRecords(r1, r2, attr1, attr2));
							//}
						}
						//increment the inner record index
						inRecordIndex++;
						
						if (outPage.size() >= pageSize) {
							//if we are full, we need to return the page
							return outPage;
						}
					}

					//We are not full, we need to check if we are at the end of the page;
					//**This logic could be put in an advance iterators function, but I realized that way too late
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
			if (needsMaterializationL || needsMaterializationR || needsDoubleMaterialization) {
				//remove extra files made for materialization
				remove("tempJoinOutput.data");
				remove("tempJoinOutput1.data");
				remove("tempJoinOutput2.data");
			}
		}

		//Couldn't figure out how to do this in time, but would've been a cool optimization
		/*void changeInput(Operator *op1, Operator *op2) {
			Operator* temp = op1;
			Operator* temp2 = op2;
			input1 = temp;
			input2 = temp2;
		}*/
};
		
#endif