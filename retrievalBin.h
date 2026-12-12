#pragma once
#include <string>
#include <vector>
#include <iostream>
using namespace std;

//retrievalBin.h class definition
// This class represents the retrieval bin of a vending machine where snacks are released for the user to pick up.

class RetrievalBin {
private:
	bool status;

	//Contents cannot be a fixed array because it does grow and shrink
	vector<string> contents;

public:
	//release adds the snack to the contents vector (adding the snack to the retrieval bin)
	void release(string snack)
	{
		contents.push_back(snack);
	}
	//retrieveSnack removes all snacks from the contents vector (emptying the retrieval bin, simulating the user picking up the snacks)
	void retrieveSnack()
	{
		cout << "You take your snacks. Enjoy!" << endl;
		cout << "Obtained: ";
		for (string s : contents) {
			cout << s << ' ';
		}
		cout << endl;
		contents.clear();
	}
};