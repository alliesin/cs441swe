#pragma once

// Door.h class definition
// This class represents a door with basic open and close functionality.
// It maintains the state of the door (open or closed) and provides methods to change and retrieve that state.
// When the program is run, it begins in a closed state (state = false), and the user can open or close the door using the provided openDoor() and closeDoor() methods.
// The door is closed when the machine is running, and it is open when the machine is being refilled.

class Door {
private:
	bool state;
	char key;
public:
	Door() {
		state = false;
		key = ' ';
	}
	void setState(bool s) {
		state = s;
	}
	bool getState() {
		return state;
	}
	void setKey(char k) {
		key = k;
	}
	char getKey() {
		return key;
	}
	void openDoor()
	{
		cout << "Opened the door." << endl;
		setState(true);
	}
	void closeDoor()
	{
		cout << "Closed the door." << endl;
		setState(false);
	}
};
