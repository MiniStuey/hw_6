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
		int pageIndex = 0;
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
				recordIndex++;

				Attribute attr = r.getAttribute(p_attr);

				if (Compare(attr.type, attr.value)) {
					outPage.push_back(r);
				}
			}

			return outPage;
		}

		bool Compare(string type, string val) {

				if (p_comp == ">") {
					if (type == "Double") {
						return (stod(val) > stod(p_val));
					} else if (type == "Integer") {
						return (stoi(val) > stoi(p_val));
					}
					else {
						return (val > p_val);
					}
				} else if (p_comp == "<") {
					if (type == "Integer") {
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
