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
#include <iostream>
using namespace std;
#include "Record.h"
#include "Operator.h"
#include "FileReader.h"

class Select : public Operator {
	private:
		Operator *input = nullptr;
		FileReader fr;
		string p_attr;
		string p_comp;
		string p_val;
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

		}

		vector<Record> next() {
			vector<Record> outPage;
			vector<Record> inPage = input->next();

			int index = 0;

			if (inPage.size() == 0) {
				return outPage;
			}

			while (outPage.size() < pageSize) {
                
                cout << "p_attr = " <<  p_attr << endl;
				Attribute attr = inPage[index].getAttribute(p_attr);
                cout << "Attr Name: " << attr.name << endl;
				if (Compare(attr.type, attr.value)) {
					outPage.push_back(inPage[index]);
				}
				

				if (index == inPage.size() - 1) {
					return outPage;
				} else {
					index++;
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
