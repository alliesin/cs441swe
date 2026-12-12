#pragma once
#include <string>
#include <iostream>
#include "packageSlot.h"
using namespace std;

// snackStorage.h class definition
// This class represents the storage of snacks in a vending machine.

class SnackStorage {
private:
    // Slots are arranged as 2D matrix with two rows and 5 slots (2x5)
    packageSlot slots[2][5];

public:
	//constructor of snackStorage, initializes the packageID for each slot in the 2x5 matrix.
    SnackStorage()
    {
        int id = 1;
        for (int i = 0; i < 2; i++)
        {
            for (int y = 0; y < 5; y++)
            {
                slots[i][y].setPackageID(id);
                id++;
            }
        }
    }

	//getters for snack and packageID based on the row and column indices of the slots in the 2x5 matrix
    string getSnack(int row, int col)
    {
        return slots[row][col].getSnack();
    }
    int getPackageID(int row, int col)
    {
        return slots[row][col].getPackageID();
    }

    //Fills each slot with the snack name
    void refill(string names[2][5])
    {
        for (int i = 0; i < 2; i++)
        {
            for (int y = 0; y < 5; y++)
            {
                slots[i][y].refill(names[i][y]);
            }
        }
    }
    
    // Drops the snack in the given slot and returns its name to be released to retrievalBin.
    string dropSnack(int row, int col) {
        if (row < 0 || row >= 2 || col < 0 || col >= 5) {
            throw out_of_range("Invalid package ID");
        }
        cout << "Dropping snack. Pick up in retrieval bin!" << endl;
        return slots[row][col].drop();
    }

};


