#pragma once
#include <string>
#include <iostream>
#include "SnackDispenser.h"
#include "Door.h"
using namespace std;

// vendingMachine.h class definition
// This class represents a vending machine that contains a snack dispenser and a door.

class vendingMachine {
private:
	bool state;
	SnackDispenser snackDispenser;
	Door door;
	int price;

public:

	vendingMachine()
	{
		// The machine is not running and needs to be refilled before operation.
		state = false;
		// Currently, all snacks are free, so the price is set to 0.
		price = 0;
	}

	void refill()
	{
		// The refill() method is responsible for refilling the vending machine with snacks.
		// Door must be open for refill, and the machine must be in a false state (not running) to allow refilling.
		if (state == false)
		{
			door.openDoor();
			snackDispenser.setRefill(true);
			snackDispenser.refillSlots();
			snackDispenser.setRefill(false);
			door.closeDoor();
			state = true;
		}
	}

	// The run() method is responsible for running the vending machine.
	// If the machine is not in a running state, it must be refilled first. Once the machine is running, it allows the user to select and purchase snacks.
	void run()
	{
		if (state == false)
		{
			cout << "Refill machine first." << endl;
			return;
		}

		// The user can select multiple snacks in one session.
		// The machine will prompt the user to select snacks until they choose to stop.
		char runagain = 'y';
		while (runagain == 'y')
		{
			snackDispenser.display();
			cout << "\nDo you want to buy another snack (y/n)? ";
			cin >> runagain;
			runagain = tolower(runagain);
		}
	}
};