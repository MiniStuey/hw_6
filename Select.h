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
		string p_val
	public:
		Select(string fileName, string attr, string comp, string val) {
			
			fr = Filereader(fileName);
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
			vecotr<Record> inPage = input->next();

			while (outPage.size() < pageSize) {

				if (endOfInputReached)

			}


		}

		parsePredicate(Record r, list<String> strings) {
			//check for middle sign
			operator = strings[1];
			type check
			for (attribute a in r) , if a.name == strings[0] {
  			return a.value operator strings[2];
}


}
