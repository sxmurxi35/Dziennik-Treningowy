#include <iostream>
#include <cstdlib>
#include <ctime>
#include "ui.h"
#include "utils.h"
#include "training.h"

using namespace std;

int main() {
	srand(time(nullptr));

	TrainingLog trainingLog;
	trainingLog.trainingsArray = nullptr;
	trainingLog.trainingsCount = 0;

	int choice = -1;
	do {
		printMenu();

		choice = readInt();
		
		switch (choice) {
			case 1:
				handleAddTraining(trainingLog);
				break;

			case 2:
				handleSearchTraining(trainingLog);
				break;

			case 3:
				handleVolume(trainingLog);
				break;

			case 4:
				handleRandomExercise();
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