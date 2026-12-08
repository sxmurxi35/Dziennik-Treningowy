#include <iostream>
#include <cstdlib>
#include "ui.h"

using namespace std;

int main() {
	int choice = -1;
	do {
		printMenu();

		cin >> choice;
		
		switch (choice) {
			case 1:
				break;

			case 0:
				cout << "\nZamykanie dziennika...\n";
				break;
			
			default:
				system("cls");
				cout << "Niepoprawna opcja \n\n";
		}
		
	} while (choice != 0);

	return 0;
}