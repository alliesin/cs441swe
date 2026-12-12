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

	// Validates a snack code like "A1" and converts it to 0-based indices.
	bool parseSnackCode(const string& input, int& row, int& col) {
		size_t start = 0, end = input.size();
		while (start < end && isspace(static_cast<unsigned char>(input[start]))) ++start;
		while (end > start && isspace(static_cast<unsigned char>(input[end - 1]))) --end;

		if (end - start != 2) return false;

		const char letter = static_cast<char>(
			toupper(static_cast<unsigned char>(input[start])));
		const char digit = input[start + 1];

		if (letter < 'A' || letter >= 'A' + 2) return false;   // rows A-B
		if (digit < '1' || digit >= '1' + 5) return false;     // cols 1-5

		row = letter - 'A';
		col = digit - '1';
		return true;
	}

	// Keeps asking until the user enters a valid code.
	// Returns false if input ends (EOF / stream error), true otherwise.
	bool promptForSnack(int& row, int& col) {
		string input;
		while (true) {
			cout << "Enter snack code (A-B, 1-5, e.g. A1): ";
			if (!getline(cin, input)) {
				return false;
			}
			if (parseSnackCode(input, row, col)) return true;
			cout << "Invalid code '" << input << "'. Please try again.\n";
		}
	}
	void display()
	{
		cout << "\nAll Snacks: " << endl;
		for (int i = 0; i < 2; i++)
		{
			cout << "Row " << static_cast<char>('A' + i) << ":" << endl;
			for (int y = 0; y < 5; y++)
			{
				string snack = storage.getSnack(i, y);
				if (snack.empty()) {
					snack = "(Sold out)";
				}
				cout << snack << " Press: " << static_cast<char>('A' + i) << (y + 1) << endl;
			}
		}

		int row, col;
		if (!promptForSnack(row, col)) {
			return;
		}

		try {
			string selectedSnack = storage.dropSnack(row, col);
			bin.release(selectedSnack);
			bin.retrieveSnack();
		}
		catch (out_of_range& e) {
			cout << "Invalid package ID" << endl;
		}
		catch (runtime_error& e) {
			cout << e.what() << endl;   // snack is out of stock
		}
	}
};