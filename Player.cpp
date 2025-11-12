#include "Player.h"
#include "Item.h"

//This is the default constructor
Player::Player() {
	hasKey = false;
	name = "";
}

//This is the constructor with parameter
Player::Player(bool i, string n) {
	hasKey = i;
	name = n;
}

//This is the accessor for the variable: hasKey
bool Player::getHasKey() {
	return hasKey;
}
//This is the accessor for the variable: name
string Player::getName() {
	return name;
}

//This is the mutator for the variable: hasKey
void Player::setHasKey(bool i) {
	hasKey = i;
}

//This is the mutator for the variable: name
void Player::setName(string n) {
	name = n;
}

//This allows the user name to be displayed
void Player::returnName() {
	cout << "Welcome " << name << "." << endl;
}

//Uses the given string parameter to check whether an item exits within the inventory
bool Player::hasItem(string choice) {
	if (inventory.find(choice) == inventory.end()) {
		return false;
	}
	else {
		return true;
	}
}

//Allows for item grabbed or picked up by the user to be saved into the inventory
void Player::addInventory(string choice, Item* item) {
	//Is saved into the hashmap for the Player
	inventory.insert(make_pair(choice, item));
}

//Use the string parameter to remove the item from inventory
void Player::removeItem(string a) {
	if (inventory.find(a) != inventory.end()) {
		inventory.erase(a);
		cout << "Item dropped!" << endl;
	}
	else {
		cout << "Item not found in inventory." << endl;
	}
}