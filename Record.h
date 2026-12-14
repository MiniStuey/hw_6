#ifndef RECORD_H
#define RECORD_H

#include <iostream>
using namespace std;

class Attribute {
    public:
        string name;
        string type;
        string value;
    
    Attribute(string n, string t, string v) {
        name = n;
        type = t;
        value = v;
    }
};

class Record {
    private:
        vector<Attribute> attributes;

    public:
        void addAttribute(Attribute attr) {
            attributes.push_back(attr);
        }

        vector<Attribute> getAttributes() {
            //This was a really nice function so I could join records in the join function, 
            //so I didn't have to write a double for loop thing to get all the attributes
            return attributes;
        }
public:
    friend ostream& operator<< (ostream& os, const Record& r) {
      int i;
      for(i = 0;i < (r.attributes.size()-1);i++) {
          os << r.attributes[i].value << ",";
      }
      os << r.attributes[i].value;
      /*for (Attribute attr : r.attributes) {
          //testing code for what the record looked like in file vvv
          //os << attr.name << ", ";
          //os << attr.type << ", ";

          //We just need the value vvv
          if(cursor < r.attributes.size()-1) {
            cursor++;
            os << attr.value << ",";
          }
          else {
              os << attr.value;
          }
          //os << endl;
      }*/
      // Finally, return os
      return os;
    }

    Attribute getAttribute(string n) {
        //allows me to search for an specific attribute in a record, it was really nice when using it in select
	    for (Attribute a : attributes) {
		if (a.name == n) {
			return a;
		}
	    }
	    return Attribute("","","");
    }


};

#endif