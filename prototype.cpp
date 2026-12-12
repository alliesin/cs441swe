#include "vendingMachine.h"
using namespace std; 

// Main function to run the vending machine simulation
// Upon first run, the machine starts in an empty state with a closed door and refills itself with snacks.
// The user can then interact with the machine to select and retrieve snacks.

int main() {
	vendingMachine machine;
	machine.refill();
	machine.run();

	return 0;
}