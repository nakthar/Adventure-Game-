#include "Item.h"

//This is the default constructor
Item::Item() {
	name = "";
	description = "";
}

//This is the constructor with parameter
Item::Item(string n, string d) {
	name = n;
	description = d;
	
}

//This is the accessor for the variable: name
string Item::getItemName() {
	return name;
}

//This is the accessor for the variable: description
string Item::getItemDescription() {
	return description;
}

//This is the mutator for the variable: name
void Item::setItemName(string n) {
	name = n;
}

//This is the mutator for the variable: description
void Item::setItemDescription(string d) {
	description = d;
}

//This enables the name and description of an item to be displayed
void Item::display() {
	cout << name << endl;
	cout << description << endl;
}

