#ifndef PROJECT_H
#define PROJECT_H

#include <vector>
#include <string>
using namespace std;
#include "Record.h"
#include "Operator.h"
#include "FileReader.h"

class Project : public Operator {
  	private:
		Operator *input;
		FileReader fr;
		vector<string> fields;


	public:
    		Project(string fileName, vector<string> fieldNames) {
			//Sends in a file case
			fr = FileReader(fileName);
			input = &fr;
            fields = fieldNames;
    		}
    		
			Project(Operator *op, vector<string> fieldNames) {
      		//Sends in a operator case
			input = op;
            fields = fieldNames;
    		}	

    		void open() {
			//calls open on the input
			if (input != nullptr) {
				input->open();
			}
            }

    		vector<Record> next() {
      			vector<Record> outPage;
				vector<Record> inPage = input->next();
      			//I get the first page with next()

				for (Record r : inPage) {
					//For each record in the page, make a new record
					Record newR;

					//For each string in the vector the user provides
					for (string s : fields) {
						//find that attribute in the record
						Attribute a = r.getAttribute(s);
						
						//maybe I should've had error handling if this if fails
						//as it stands, if one record fails, then pages won't adhere to pageSize
                        if (a.name != "") {
							//if the attribute exists, add it

                            newR.addAttribute(a);
                        }
					}

					//since the number of records will be the same, I don't deal with pointers
					//with the exception of the if case above
					outPage.push_back(newR);
				}

				return outPage;
			}

    		void close() {
      			if (input != nullptr) {
				input->close();
				}
    		}
};

#endif