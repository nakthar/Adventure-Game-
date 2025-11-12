//These are my header files
#pragma once
#include "item.h"
using namespace std;
#include <string>
#include <unordered_map>

//This is the class called Room
class Room
{
private:
	//Contains unordered hashmap for both this class and the Item class
	unordered_map<string, Room*> rooms;
	unordered_map<string, Item*> item;

	//These are the private variables for this class
	string name;
	string description;
	bool keyLock;
	bool passLock;

public:
	//These two are the default constructor and constructor with parameter
	Room();
	Room(string, string, bool, bool);

	//These are the accessors for the private variables
	string getName();
	string getDescript();
	bool getKeyLock();
	bool getPassLock();

	//These are the mutator for the private variables
	void setName(string);
	void setDescript(string);
	void setKeyLock(bool);
	void setPassLock(bool);

	//This function allows item to be added
	void addItem(string, Item*);

	//This functions returns the item 
	Item* getItem(string);

	//This function checks to see if an item exists
	bool itemExist(string);


	//This function allows for a neighboring room to be added 
	void addNeighbors(string, Room*);

	//This function returns the room position
	Room* getNeighbors(string);

	//This function checks to see if a room exists
	bool roomExist(string);

	//This function couts the name and description
	void display();

	//This function is for a option in the main called inspect, which enables the user to be able to inspect the name and description of an item
	void inspectItem(string, Room*, Item*);

	//This function checks to see if the user input a valid int input
	bool validInput(int&);

};


