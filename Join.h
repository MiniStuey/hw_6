2 strings

string 1 = s1;
string 2 = s2;
fieldName = s1; in open
vector1 in open
vector2 in open

//pay the toll of reading in both blocks in once in open()
//added to a vector of pages;

open() {
	if (vector1.size() > vector2.size()) {
		//vector1 is the outer loop
		iterationCheck = true;
	}
	else if (vector1.size() == vector2.size()) {
		iterationCheck = false;
	}
	else {
		//vector2 is the outer loop
		Vector<Page> temp = vector1;
		vector1 = vector2;
		vector2 = temp;
		iterationCheck = true;
	}
	if (outPageIndex >= vector1.size() && iterationCheck) {
		//checks if we are done with the larger vector, only checks vector1 because it is always the bigger one
		return outPage;
	}
	else if (!iterationCheck && inPageIndex >= vector2.size()) {
		//checks if we are done with either vector, only checks 1 because they are equal in size
		return outPage;
	}

next() {

	if(iterationCheck) {
		int inRecordIndex = 0;
	}

	while(outPage.size < pageSize) {
		for record r1 in vector1[outPageIndex] {
			if (vector1[outPageIndex].isEmpty()) {
				return outPage;
			}
			for record r2 in vector2[inPageIndex] {
				//it can never reach here with a full page;
				outPage.add(joinRecords(r1, r2, fieldName));
				inRecordIndex++;
				if (outPage.size() >= pageSize) {
					//if we are full, we need to return the page
					return outPage;
				}
				//We are not full, we need to check if we are at the end of the page;
				if (inRecordIndex >= vector2[inPageIndex].size()) {

					
					if (outPage.size() < pageSize) {
						//if we are still under the page size, we need to check if we are at the end of the page
						if (inRecordIndex >= vector2[inPageIndex].size()) {
							//we are at the end of the page, we need to break out of the loop so we can have the outer loop increment the record index
							inRecordIndex = 0;
							break;
						}
						//if we are not full, and we are not at the end of the page, we can continue to add records
					}
				}
			}
			//Index 1 and outRecordIndex should only be incremented when we are out of pages and records in vector2 
			//This means we need to check if we are at the end of the inner page, if we are, we need to increment the inner page index and reset the record index
			if (inRecordIndex >= pageSize) {
				inPageIndex++;
				inRecordIndex = 0;
			}

			//we now need to check if we are out of inner pages, if we are, we need to increment the outer page index and reset the inner page index
			if (inPageIndex >= vector2.size()) {
				outRecordIndex++;
				input2->close();
				input2->open();
				inPageIndex = 0;
			}


			//check if we are at the end of the page's index, if we are, we need to increment the outer page index and reset the record index
			if (outRecordIndex >= pageSize) {
				outPageIndex++;
				outRecordIndex = 0;
			}

			//check if we are at the end of the outer page's index;
			if (outPageIndex >= vector1.size()) {
				return outPage;
			}
		}
	}
}

joinRecords(Record r1, Record r2, string fieldName) {
	Record newR;
	for (Attribute a : r1.attributes) {
		newR.addAttribute(a);
	}
	for (Attribute a : r2.attributes) {
		if (a.name != fieldName) {
			newR.addAttribute(a);
		}
	}
	return newR;
}