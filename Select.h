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