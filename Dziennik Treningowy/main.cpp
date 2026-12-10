#include <iostream>
#include <cstdlib>
#include "ui.h"
#include "training.h"

using namespace std;

int main() {
	TrainingLog trainingLog;
	trainingLog.trainingsArray = nullptr;
	trainingLog.trainingsCount = 0;

	int choice = -1;
	do {
		printMenu();

		cin >> choice;
		
		switch (choice) {
			case 1:
				handleAddTraining(trainingLog);
				break;

			case 0:
				cout << "\nZamykanie dziennika...\n";
				break;
			
			default:
				system("cls");
				cout << "Niepoprawna opcja \n\n";
		}
		
	} while (choice != 0);

	trainingLog.clearMemory();
	return 0;
}