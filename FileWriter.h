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
      needsInitialization = true;
    }

    void writeLine(vector<Record> records) {
        if(records.empty()) {
            return;
        }

        if (needsInitialization) {
            for (Record r : records) {
                for (Attribute attr : r.getAttributes()) {
                    attributeNames.push_back(attr.name);
                    attributeTypes.push_back(attr.type);
                }
                break; // only need to get the first record to get the attribute names and types
            }
            file << join(attributeNames, ",") << endl;
            file << join(attributeTypes, ",") << endl;
            file << "---------------------------" << endl; // in order to separate the header from the data, we will add a line of dashes
            needsInitialization = false;
        }
        for (Record r : records) {
            vector<string> attributeValues;
            for (Attribute attr : r.getAttributes()) {
                attributeValues.push_back(attr.value);
            }
            file << join(attributeValues, ",") << endl;
        }
    }

        void close() {
        file.close();
    }
};

#endif