#include "Item.h"
using namespace std;
#include <string>
#include <unordered_map>
#pragma once

//This is the class called Player
class Player
{
private:
	//This is the unorder hashmap for this class
	unordered_map<string, Item*> inventory;

	//This is the private variable
	bool hasKey;
	string name;

public:
	//These two are the default constructor and the constructor with parameter
	Player();
	Player(bool, string);

	//These are the accesor for the variable
	bool getHasKey();
	string getName();

	//These are the mutator for the variable
	void setHasKey(bool);
	void setName(string);

	//Displays the user name
	void returnName();

	//This function returns whether an item is in the inventory or not
	bool hasItem(string);

	//This function allows item to be added into the inventory
	void addInventory(string, Item*);

	//This function allows an item in the inventory to be removed
	void removeItem(string);
};

