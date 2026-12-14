#include <iostream>
using namespace std;

#include "Project.h"
#include "Join.h"
#include "Select.h"
#include "FileReader.h"

int main() {

  Select op1("student.data", "GPA", "<", "3.8");

  Select op4("student.data", "GPA", ">", "3.0");

  Join op2(&op1, &op4, "GPA", "GPA");
  op2.open();

  Select op3("student.data", "GPA", ">", "3.0");
  op3.open();

  int recordCount=0;
  int pageCount=0;

  int recordCount2=0;
  int pageCount2=0;

  int recordCount3 = 0;
  int pageCount3 = 0;

  /*
  Record r;
  Attribute a = Attribute("name", "string", "n");
  r.addAttribute(a);
  cout << r << endl;
  */

  /*vector<Record> page;
  do {
    pageCount++;
    page = op1.next();
    cout << "-----------------Page-----------------" << endl;
    for(auto record : page) {
      recordCount++;
      cout << record << endl;
    }
  } while (page.size() > 0);

  cout << "[Finished]" << endl;
  cout << "    pages  received: " << pageCount << endl;
  cout << "   records received: " << recordCount << endl;
  */

  //FileReader testing ^^^

  //Join testing (for double materialization) vvv
  vector<Record> page2;
  do {
    pageCount2++;
    page2 = op2.next();
    cout << "-----------------Page-----------------" << endl;
    for(auto record : page2) {
      recordCount2++;
      cout << record << endl;
    }
  } while (page2.size() > 0);

  cout << "[Finished]" << endl;
  cout << "    pages  received: " << pageCount2 << endl;
  cout << "   records received: " << recordCount2 << endl;


  //Select testing vvv
  cout << "\n\n Select Test \n\n" << endl;
  vector<Record> page3;
  do {
      pageCount3++;
      page3 = op3.next();
      cout << "-----------------Page-----------------" << endl;
      for (auto record : page3) {
          recordCount3++;
          cout << record << endl;
      }
  } while (page3.size() > 0);

  cout << "[Finished]" << endl;
  cout << "    pages  received: " << pageCount3 << endl;
  cout << "   records received: " << recordCount3 << endl;

  op2.close();
  op3.close();

  return 0;
}
