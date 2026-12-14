/*
3 strings

string 1 = s1;
string 2 = s2;
string 3 = s3;

while(outPage.size() < pageSize) {
	if nextline == null {
	return outPage;
	}

	for Record r : inpage {
		if parsePredicate(r) {
			outPage.add(r);
		}
	}
}
return outPage;

parsePredicate(Record r, list<String> strings) {
//check for middle sign
operator = strings[1];
type check
for (attribute a in r) , if a.name == strings[0] {
  return a.value operator strings[2];
}

This was our psuedo code blueprint ^^^, and we thought to keep it in instead of deleting it.
*/


#ifndef SELECT_H
#define SELECT_H
#include <string>
#include <vector>
#include <string>
using namespace std;
#include "Record.h"
#include "Operator.h"
#include "FileReader.h"

class Select : public Operator {
	private:
		Operator *input;
		FileReader fr;
		string p_attr;
		string p_comp;
		string p_val;
		int recordIndex = 0;
		vector<Record> inPage;
	
	public:
		Select(string fileName, string attr, string comp, string val) {
			
			fr = FileReader(fileName);
			input = &fr;
			p_attr = attr;
			p_comp = comp;
			p_val = val;
		}

		Select(Operator *op, string attr, string comp, string val) {
			
			input = op;
			p_attr = attr;
			p_comp = comp;
			p_val = val;
		}


		void open() {
			if (input != nullptr) {
				input->open();
			}

			inPage = input->next();
			recordIndex = 0;

			//initialized pointers here, so we can start reading from the first page of the input operator

		}

		vector<Record> next() {
			vector<Record> outPage;
			
			//while not full
			while (outPage.size() < pageSize) {

				//Check if we need a new page
				if (recordIndex >= inPage.size()) {
					//get next page
					inPage = input->next();
					recordIndex = 0;

					//Return if it is empty
					if (inPage.empty()) {
						break;
					}
				}

				// Get record at the current index
				Record r = inPage[recordIndex];
				// Increment index for the next iteration
				recordIndex++;

				Attribute attr = r.getAttribute(p_attr);
				//use getAttribute to get the specific attribute from the record, then compare it to the predicate values

				if (Compare(attr.type, attr.value)) {
					//This does the logic of the compare ^^^
					outPage.push_back(r);
				}
			}

			return outPage;
		}

		bool Compare(string type, string val) {

				//First check what the character was
				if (p_comp == ">") {
					//Then check the type of the attribute
					if (type == "Double") {
						//change the string to the type it should be and then compare them
						return (stod(val) > stod(p_val));
					} else if (type == "Integer") {
						return (stoi(val) > stoi(p_val));
					}
					else {
						return (val > p_val);
					}
				} else if (p_comp == "<") {
					if (type == "Double") {
						return (stod(val) < stod(p_val));
					}
					else if (type == "Integer") {
						return (stoi(val) < stoi(p_val));
					}
					else {
						return (val < p_val);
					}
				} else if (p_comp == "=") {
					return (val == p_val);
				} else {
					return (val != p_val);
				}
		}

		void close() {
			if (input != nullptr) {
				input->close();
			}
		}
};
#endif
