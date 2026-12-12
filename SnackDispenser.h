#pragma once
#include <string>
#include <iostream> 
#include <exception>
#include "snackStorage.h"
#include "retrievalBin.h"
using namespace std;

// SnackDispenser.h class definition
// This class represents a snack dispenser in a vending machine that interacts with the snack storage and retrieval bin.
// It provides methods to refill the snack slots, display available snacks, and handle user selections.

class SnackDispenser
{
private:
	SnackStorage storage;
	RetrievalBin bin;
	string names[2][5];
	bool refill;

	//If SnackDispenser is in a refill state, it will refill the snack slots with predefined snack names. Otherwise, it will not perform any refill operation.
public:
	SnackDispenser()
	{
		refill = false;
	}
	void setRefill(bool state)
	{
		refill = state;
	}

	//creates a 2D array of snack names to be used for refilling the snack slots in the vending machine.
	void createSnacks()
	{
		string snacks[10] =
		{
			"Lays Chips", "Pretzels", "Popcorn", "Oreos", "Hersheys",
			 "Salted Peanuts", "KitKat","M&Ms", "Doritos Purple", "Skittles"
		};

		int n = 0;
		for (int i = 0; i < 2; i++)
		{
			for (int y = 0; y < 5; y++)
			{
				names[i][y] = snacks[n];
				n++;
			}
		}
	}
	//Refills the snack slots in the vending machine with the predefined snack names if the SnackDispenser is in a refill state. 
	//It calls createSnacks() to populate the names array and then uses the refill() method of the SnackStorage class to fill the slots with the corresponding snack names.
	void refillSlots()
	{
		if (refill)
		{
			createSnacks();
			cout << "Refilling slots." << endl;
			storage.refill(names);
		};
	}

// Validates a snack code like "A1" and converts it to 0-based array indices.
//   "A1" -> row 0, col 0      "B5" -> row 1, col 4
// Accepts upper/lower case and surrounding whitespace (" a1 ", "b3").
// Returns true and fills row/col only if the code is valid; otherwise returns
// false and leaves row/col untouched.
	bool parseSnackCode(const std::string& input, int& row, int& col) {
		// Trim leading/trailing whitespace
		size_t start = 0, end = input.size();
		while (start < end && std::isspace(static_cast<unsigned char>(input[start]))) ++start;
		while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) --end;

		// Must be exactly 2 characters: one letter + one digit
		if (end - start != 2) return false;

		const char letter = static_cast<char>(
			std::toupper(static_cast<unsigned char>(input[start])));
		const char digit = input[start + 1];

		// Row: 'A'..'B' -> 0..1
		if (letter < 'A' || letter >= 'A' + 2) return false;

		// Column: '1'..'5' -> 0..4
		if (digit < '1' || digit >= '1' + 5) return false;

		row = letter - 'A';
		col = digit - '1';
		return row, col;
	}

	// Example usage: keep asking until the user enters a valid code.
	string promptForSnack(int row = 2, int col = 5) {
		std::string input;
		while (true) {
			std::cout << "Enter snack code (A-B, 1-5, e.g. A1): ";
			if (!std::getline(std::cin, input)) {   // EOF / stream error
				row = col = -1;
				return;
			}
			if (parseSnackCode(input, row, col)) return row, col;
			std::cout << "Invalid code '" << input << "'. Please try again.\n";
		}
	}

	void display()
	{
		//Asks the customer to choose a snack
		int choice;

		// Display the available snacks in a 2x5 grid format, showing the snack name and its corresponding package ID for selection.
		cout << "\nAll Snacks: " << endl;
		for (int i = 0; i < 2; i++)
		{
			//Row 0 is row A
			if (i == 0) {
				cout << "Row A:" << endl;
			}
			//Row 1 is row B
			else {
				cout << "Row B:" << endl;
			}
			//
			for (int y = 0; y < 5; y++)
			{
				string snack = storage.getSnack(i, y);

				if (snack.empty()) {
					snack = "(Sold out)";
				}
				cout << snack << " Press: " << storage.getPackageID(i, y) << endl;
			}
		}

		//Ask for input
		promptForSnack();
		
		//Checks to see if that snack exists in snackStorage, grabs it, and releases it to retrievalBin
		try {
			string selectedSnack = storage.dropSnack(choice);
			bin.release(selectedSnack);
			bin.retrieveSnack();
		}
		catch (out_of_range& e) {
			cout << "Invalid package ID" << endl; //Catches out_of_range exception from snackStorage if the user enters an invalid package ID
		}
		catch (runtime_error& e) {
			cout << e.what() << endl;   //Catches runtime_error exception from snackStorage if the user selects a snack that is out of stock
		}
	}

};