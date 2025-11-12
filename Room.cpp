//Header files
#include "Room.h"
using namespace std;
#include <iostream>
#include "Item.h"

//Default constructor
Room::Room() {
	name = "";
	description = "";
	keyLock = false;
	passLock = false;

}

//Constructor with parameter
Room::Room(string n, string d, bool k, bool p) {
	name = n;
	description = d;
	keyLock = k;
	passLock = p;
}

//Accesor for the variable: name
string Room::getName() {
	return name;
}

//Accessor for the variable: description
string Room::getDescript() {
	return description;
}

//Accessor for the variable: keyLock
bool Room::getKeyLock() {
	return keyLock;
}

//Accessor for the variable: passLock
bool Room::getPassLock() {
	return passLock;
}

//Mutator for the variable: name
void Room::setName(string n) {
	name = n;
}

//Mutator for the variable: description
void Room::setDescript(string d) {
	description = d;
}

//Mutator for the variable: keyLock
void Room::setKeyLock(bool k) {
	keyLock = k;
}

//Mutator for the variabel: passLock
void Room::setPassLock(bool p) {
	passLock = p;
}

//Adds a item pointer to the object item
//Enables for the item to be called using the string
void Room::addItem(string a, Item* b) {
	item[a] = b;
}

//Returns an item that matches the given parameter
Item* Room::getItem(string a) {
	return item[a];
}

//Allows for neighbors or other rooms to be added
//Enables for the rooms to be connected
void Room::addNeighbors(string a, Room* b) {
	rooms[a] = b;
}

//Returns the neighbor position that matches the given parameter 
Room* Room::getNeighbors(string a) {
	return rooms[a];
}

//Checkes to see if the given parameter (room) exists in the Room hashmap
bool Room::roomExist(string a) {
	bool isFound;
	if (rooms.find(a) == rooms.end()) {
		isFound = false;
	}
	else {
		isFound = true;
	}
	return isFound;
}

//Checks to see if the given parameter (item) exits in the Item hashmap
bool Room::itemExist(string a) {
	bool isFound;
	if (item.find(a) == item.end()) {
		isFound = false;
	}
	else {
		isFound = true;
	}
	return isFound;
}

//Displays the name and description of a room
void Room::display() {
	cout << name << endl;
	cout << description << endl;
}

//Is done to avoid repeated coding
//This takes the user input on the item selected and displays its name and description
void Room::inspectItem(string choice, Room* currentRoom, Item* selectedItem) {
	if (selectedItem) {
		selectedItem->display();
	}
}

//This validates if the user's input can be accepted as an int 
//Ensures that a problem doesn't occur should the user input a string instead of a int in a int variable
bool Room::validInput(int &choice) {
	cin >> choice;

	cout << endl;

	if (cin.fail()) {
		//If not, then its informs the user 
		cout << "Invalid Input!" << endl;
		cin.clear();
		//This specifies how many characters to ignore
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return true;
	}
}

