//This program makes uses of maps to allow its user to be able to manually explore the map of the game as they search for hints and items to find the exit
//Written by: Nasrin Akthar
#include <iostream>
using namespace std;
#include "Room.h"
#include "Item.h"
#include "Player.h"
#include <map>


int main() {
	//These two are the hashmap Item with their corresponding object name
	unordered_map<string, Item> item;
	unordered_map<string, Item*> itemsInGame;

	string choice = "up";
	int choice1;
	int choice2;
	string passcode;
	string name;

	//Here the items get defined with corresponding name and description
	Item paper("You have found a hint!", "You take out the note. The note says: \nFind the key hidden among one of the rooms and get your chance to survive. \nBut remember, each room has its OCCUPANT and THEY are always in search for a companion, dinner, or freedom. \nFollow the hints and THEY cannot do you any harm. \nBreak it and you become the OCCUPANT. \nAnd remember: you cannot let them know you are not one of THEM!");
	Item clothes("You search through the clothes.", "Rutle~ Rustle~ Rustle~ \nThere is nothing among the clothes.");
	Item drip("You search for the mystery behind the dripping water.", "You look up and see the CREATURE. \nIT has been crawling there the whole time with the blood dripping down its extended fingers which has been reaching for your scalp \n...Game over");
	Item mirror("You chose the mirror stand.", "You reach the mirror and notice a line of words written with blood: \nThe key is hidden among one of the boxes in the inner room of Room 2. \nBeware! For IT might be hidden among them. \nFind the right box, and you leave. \nFind the wrong box, and you stay. \n3242005");
	Item keyhole("You chose to find the mystery behind the light through the keyhole.", "You reach the door and bend down to look through the keyhole. \nYou see a bloodshot eye on the other side. \nYou have seen IT and IT has seen you. \n... Game over");
	Item red("You chose the red box.", "You open the box and find a red key inside");
	Item key("You chose to take the key.", "You notice that the key is not actually red but is covered in blood.");
	Item green("You chose the green box.", "You open the box and find the CREATURE curled up inside it. \nYou have chosen IT and IT has chosen you as its companion. \n...Game over");
	Item yellow("You chose the yellow box.", "You open the box and find it empty.");

	//Here the keys serve as identifier for the defined items above
	//As in, should the user input "paper" then the program knows to look for the corresponding value - paper - defined above
	itemsInGame["paper"] = &paper;
	itemsInGame["clothes"] = &clothes;
	itemsInGame["drip"] = &drip;
	itemsInGame["mirror"] = &mirror;
	itemsInGame["keyhole"] = &keyhole;
	itemsInGame["key"] = &key;
	itemsInGame["green"] = &green;
	itemsInGame["yellow"] = &yellow;

	//Here the rooms get defined with corresponding name and description
	Room begin("Starting Scene:", "You are standing inside an apartment room. There is a door in front of you", false, false);
	Room hallway("Hallway Scene:", "You open the door and see a big window in front of you blocked with woods \nTo your left is a steel door \nTo your right is a long hallway with doors on the left side", false, false);
	Room leftHallway("Door Scene:", "You have reached the door and notice a slip of paper stuck between the door gap.", true, false);
	Room rightHall2("In front of room 2:", "You have reached the end of the hallway, to your left is the second door.", false, false);
	Room rightHall1("In front of room 1:", "Tap-Tap..Tap-Tap.. \nYou have reached the first room. \nTo your left is a door and ahead lies another door.", false, false);
	Room room1("Room 1:", "You enter the room and notice that there are clothes; Lots of clothes strewn all over the place. \nBut no furniture and water in sight but a seemingly dripping sound. \nOn the other side of the room is another door.", false, false);
	Room innerRoom1("Inner room: ", "You enter the room and notice that this time the room has furniture, but no clothes. \nIn front of you there is a mirror with words written in blood. \nTo your right is a locked door with red light leaking from the keyhole.", false, false);
	Room room2("Room 2:", "You enter the room and notice an empty room with nothing except a door on the other side.", false, false);
	Room room2Door("Door scene:", "The door is locked. A 7 digit passcode is required.", false, true);
	Room innerRoom2("Click! You have opened the door...", "You enter the room and find something peculiar about it: boxes. \nThree big boxes laid out on the middle of the room ranging in different colors: red, green, yellow.", false, false);
	Room exit("Exit scene:", "The door opens and bright light shines down on you. \nCongratulations! You have survive this disaster. \nEnjoy your new found life until our next meeting...", false, false);

	//A player object called player1 is created and initializes the player name and sets it to false, indicating that they currently do not possess a key 
	Player player1(false, "Kaylie");

	//This represents the player's current beginning location
	Room* currentRoom = &begin;
	//This is set to null to indicate that nothing has been selected yet
	Item* selectedItem = nullptr;
	//This one creates a pointer and sets it to the object player1
	Player* player = &player1;
	

	//For estbalishes connections between each rooms
	//Allows the players to move from one room to another
	begin.addNeighbors("up", &hallway);
	hallway.addNeighbors("left", &leftHallway);
	leftHallway.addNeighbors("down", &hallway);
	hallway.addNeighbors("right", &rightHall1);
	rightHall1.addNeighbors("down", &hallway);
	rightHall1.addNeighbors("left", &room1);
	rightHall1.addNeighbors("up", &rightHall2);
	rightHall2.addNeighbors("left", &room2);
	rightHall2.addNeighbors("down", &rightHall1);
	room1.addNeighbors("up", &innerRoom1);
	room2.addNeighbors("up", &room2Door);
	room2Door.addNeighbors("down", &room2);
	room2Door.addNeighbors("3242005", &innerRoom2);
	room1.addNeighbors("down", &rightHall1);
	room2.addNeighbors("down", &rightHall2);
	innerRoom1.addNeighbors("down", &room1);
	innerRoom2.addNeighbors("down", &room2);
	leftHallway.addNeighbors("up", &exit);

	//This establishes which items are avilable in which room
	leftHallway.addItem("paper", &paper);
	room1.addItem("clothes", &clothes);
	room1.addItem("drip", &drip);
	innerRoom1.addItem("mirror", &mirror);
	innerRoom1.addItem("keyhole", &keyhole);
	innerRoom2.addItem("red", &red);
	innerRoom2.addItem("yellow", &yellow);
	innerRoom2.addItem("green", &green);
	innerRoom2.addItem("key", &key);

	//User is asked for their name
	cout << "Please enter your name: ";
	cin >> name;

	cout << endl;

	//User name gets saved
	player->setName(name);
	//And then ouputted with a welcome message
	player->returnName();

	cout << endl;

	//This provides a backstory and direction to the user
	cout << "Welcome to the Midnight Apartment" << endl;
	cout << "---------------------------------" << endl;

	cout << "Let this game begin!" << endl;
	
	cout << endl;

	cout << "Tick..Tock..Tick...Tock...CLOCK!" << endl;
	cout << endl;

	cout << "Background:" << endl;
	cout << "There is 30 minutes left before MIDNIGHT." << endl;
	cout << "Find the exit before the clock strikes and THEY wake up!" << endl;
	cout << "Remember: THEY cannot do anything to you before then as long as they don't break the rules" << endl;
	cout << "The rules as hidden among the hints" << endl;
	cout << "Lastly, remember that you are a human and not IT" << endl;
	cout << endl;
	cout << "HURRY! Times running out." << endl;
	cout << endl;

	//Tips on the keywords the user can enter for each corresponding move and item
	cout << "Move keyword: up, down, left, right" << endl;
	cout << "Item keyword: paper, clothes, drip, mirror, keyhole, red, yellow, green, key" << endl;

	cout << "Scene Uploading..." << endl;

	cout << endl;

	currentRoom->display();

	//This ensures that the program keeps looping as long as the currentRoom is not the exit and the user does choose the following item: green, drip, keyhole
	while ((currentRoom != &exit) && (choice != "green") && (choice != "drip") && (choice != "keyhole")) {

		cout << endl;

		//User chooses if they want to move to choose an item
		cout << "What do you want to do: " << endl;
		cout << "1. Move" << endl;
		cout << "2. Choose an item" << endl;
		cout << "3. Exit" << endl;

		//Checks to see if the user input is valid
		if (currentRoom->validInput(choice1) == true) {
			continue;
		}

		//If the user chooses to move
		if (choice1 == 1) {
			//They are asked for the direction
			cout << "Which direction do you want to go? " << endl;
			cout << "Hint: Enter one of the keyword" << endl;
			cout << "Hint: Enter [back] to do go back to previous choice" << endl;
			//User input
			cin >> choice;

			cout << endl;

			//Takes the user back to the previous options
			if (choice == "back") {
				continue;
			}

			//Checks to see if the direction which the user chooses exists
			while ((currentRoom->roomExist(choice) == false)) {
				//If not, then user is asked to choose another direction
				cout << "Error! There is no space to move that way." << endl;
				cout << "Enter again: ";
				cin >> choice;
				cout << endl;
			}

			//Sets the currentRoom to the room which the user ends up being after choosing a existing direction
			currentRoom = currentRoom->getNeighbors(choice);

			//The name and description of the current room gets displayed
			currentRoom->display();

			//Checks to see if the room that the user chose has a locked door
			//If yes, then the user is prevented from going beyond it unless they were to open
			if (currentRoom->getKeyLock() == true) {
				cout << "Warning! The door is locked. You cannot move beyond this door." << endl;
			}

			//Checks to see if the room that the user chose has a passcode locked door
			if (currentRoom->getPassLock() == true) {
				//If yes, user is asked to enter the passcode
				cout << "Enter the passcode: " << endl;
				cin >> passcode;

				cout << endl;

				//Should they get the passcode right, then they are taken to the corresponding room
				if (passcode == "3242005") {
					currentRoom = currentRoom->getNeighbors(passcode);
					currentRoom->display();
				}
				else {
					//If not, then the user is asked to re-enter the passcode
					while (passcode != "3242005") {
						cout << "Incorrect password!" << endl;
						cout << "Hint: Enter [back] to go back to your previous choice" << endl;
						cout << "Enter again: ";
						cin >> passcode;

						//Allows the user to break out of the loop and go back to previous choices
						if (passcode == "back") {
							break;
						}
					}
					//Informs the user on their current room position after a passcode failure
					currentRoom->display();
					
				}
			}
		}
		//Should the user choose on an item instead
		else if (choice1 == 2) {
			//Then they are asked to make a choice being grabbing, inspecting or using an item
			cout << "Do you want to grab, inspect, use  or drop an item?" << endl;
			cout << "1. Grab" << endl;
			cout << "2. Inspect" << endl;
			cout << "3. Use" << endl;
			cout << "4. Drop" << endl;
			//Enables the user to go back to previous options
			cout << "5. Go back" << endl;
			
			//Checks to see if the user has entered a valid input
			if (currentRoom->validInput(choice2) == true) {
				continue;
			}

			//Should the user choose to grab an item
			if (choice2 == 1) {
				//Then they are asked to enter the name of the item
				cout << "What item do you want to grab?" << endl;
				cin >> choice;

				cout << endl;

				//Checks to see if the item is takeable
				if (currentRoom->getItem(choice) == nullptr) {
					//If no, then user is informed of such
					cout << "This item cannot be taken." << endl;
				}
				else {
					//If yes, then user gets informed of an item added to inventory
					cout << "Item added to the inventory!" << endl;
				}

				//The grabbed item gets saved into the inventory here
				Item* itemPtr = itemsInGame[choice];
				player->addInventory(choice, itemPtr);
			}
			//Should the user choose to inspect an item
			else if (choice2 == 2) {
				//Then they are asked for the name of the item
				cout << "What item do you want to inspect?" << endl;
				cin >> choice;
				cout << endl;

				//Checks to see if the item exists in the current room
				if (currentRoom->itemExist(choice) == false) {
					cout << "Error! This item cannot be inspected." << endl;
				}

				//Gets the info of the item in the current room through the function: getItem and user choice
				//The object selectedItem gets updated 
				selectedItem = currentRoom->getItem(choice);

				//The function: inspectItem gets called and the corresponding item name and description gets displayed should the item exist
				currentRoom->inspectItem(choice, currentRoom, selectedItem);

			}
			//Should the user choose to use an item
			else if (choice2 == 3) {
				//Then they are asked to enter the name of the item
				cout << "Which item do you want to use?" << endl;
				cin >> choice;

				cout << endl;

				//Checks to see if the user does possess the item within their inventory and if the currentRoom they are in has a locked door 
				if ((player->hasItem(choice) == true) && (currentRoom->getKeyLock() == true)) {
					//If yes to both, then the locked door is opened with the corresponding item
					currentRoom->setKeyLock(false);
					cout << "The door has been unlocked!" << endl;
				}
				//Checks to see if the user has the item in inventory and if the current room has a locked door
				else if ((player->hasItem(choice) == true) && (currentRoom->getKeyLock() == false)) {
					//If the door is not locked, then the corresponding item cannot be used 
					cout << "This item cannot be used." << endl;
				}
				//If the user does not possess the item, then they are informed as such
				else {
					cout << "You don't possess this item in inventory." << endl;
				}
			}
			//Should user choose to drop an item
			else if (choice2 == 4) {
				//Then they are asked to enter the name of the item
				cout << "Which item do you want to drop?" << endl;
				cin >> choice;

				cout << endl;

				//Then the function removeItem is called to remove the item from the inventory
				player->removeItem(choice);
			}


		}
		//Should the use choose 3, then they are exited out of the game
		else if (choice1 == 3) {
			cout << "You have exited out of the game." << endl;
			break;
		}

	}
	
	




	return 0;
}