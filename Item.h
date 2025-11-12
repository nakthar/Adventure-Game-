#pragma once
#include <iostream>
#include <unordered_map>
using namespace std;

//This is the class called Item
class Item
{
	//These are the private variabels
private:
	string name;
	string description;

public: 
	//These two are the default constructor and the constructor with parameter
	Item();
	Item(string, string);

	//These are the accessor for the variable
	string getItemName();
	string getItemDescription();
	
	//These are the mutator for the variable
	void setItemName(string);
	void setItemDescription(string);

	//This function displays the name and description of an item
	void display();
};

