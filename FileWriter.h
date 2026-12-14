#ifndef FILEWRITER_H
#define FILEWRITER_H

#include <vector>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;
#include "Record.h"
#include "Operator.h"

string join(vector<string> values, string delimiter) {
    //This allows me to join items with a specific character, in this case ','
    string result = "";

    for (int i = 0; i < values.size(); i++) {
        result += values[i];

        if (i < values.size() - 1) {
            result += delimiter;
        }
    }

    return result;
}

class FileWriter {
    private:
    fstream file;
    string line;
    string filename;
    int currPage = 0;
    vector<string> attributeNames;
    vector<string> attributeTypes;
    bool needsInitialization = false;
    public:

    FileWriter() {
    }

    FileWriter(string fname) {
        filename = fname;
    }

    void open() {
      file.open(filename, ios::out);
      //checks if we need to put in the metadata
      needsInitialization = true;
    }

    void writeLine(vector<Record> records) {
        //This writes a page at a time
        if(records.empty()) {
            return;
        }

        if (needsInitialization) {
            //put in the metadata by getting the names and types of the attributes
            for (Record r : records) {
                for (Attribute attr : r.getAttributes()) {
                    attributeNames.push_back(attr.name);
                    attributeTypes.push_back(attr.type);
                }
                break; // only need to get the first record to get the attribute names and types
            }
            //write the records to file
            file << join(attributeNames, ",") << endl;
            file << join(attributeTypes, ",") << endl;
            file << "---------------------------" << endl; // in order to separate the header from the data, we will add a line of dashes
            needsInitialization = false;
        }
        //The actual writing stuff
        for (Record r : records) {
            vector<string> attributeValues;
            for (Attribute attr : r.getAttributes()) {
                attributeValues.push_back(attr.value);
            }
            file << join(attributeValues, ",") << endl;
        }
    }

        void close() {
        //closing the file at the end
        file.close();
    }
};

#endif