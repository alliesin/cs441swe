#pragma once
#include <string>
#include <stdexcept>
using namespace std;

// packageSlot.h class definition
// This class represents a package slot in a vending machine that can hold up to 5 items of the same snack.
// The class provides methods to get the current snack (getSnack()), check if the slot is empty (isEmpty()), refill the slot with a new snack (refill()), and drop an item from the slot (dropSnack()).

class packageSlot {
private:   
	string coil[6];
	int packageID;

public:
	
	packageSlot()
	{
		//Initialize the package slot creating coil posiitons 1-5 with the same snack name, and position 0 as a placeholder for an empty slot.
		packageID = 0;
		for (int i = 1; i < 6; i++)
		{
			coil[i] = coil[0]; 
		}
	}

	
	string getSnack()
	{
		return coil[1];
	}
	int getPackageID()
	{
		return packageID;
	}
	void setPackageID(int id)
	{
		packageID = id;
	}
	// The zero index of the coil array is used as a placeholder to represent an empty slot, while indices 1-5 hold the actual snack items.
	bool isEmpty()
	{
		return (coil[0] == coil[1]);
	}
	//Populate the slot with a snack type, filling all 5 positions in the coil array with the same snack name.
	void refill(string snack)
	{
		for (int i = 1; i < 6; i++)
		{
			coil[i] = snack;
		}
	}
	
	// When a snack is dropped using dropSnack(), the snack is sent to the retrievalBin.h and the items in the slot are shifted down to fill the empty space, simulating a real vending machine coil.
	string drop() 
	{
		//Snack cannot be dropped if the slot is empty, so throw an exception
		if (isEmpty())
		{
			throw runtime_error("Out of stock!");
		}

		string droppedSnack = coil[1];

		// All items move down to decrease stock
		for (int i = 1; i < 5; i++)
		{
			coil[i] = coil[i + 1];
		}

		coil[5] = coil[0];

		return droppedSnack; 
	}
};