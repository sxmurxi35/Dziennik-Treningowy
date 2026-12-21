#include <iostream>
#include <cstdlib>
#include <ctime>
#include "ui.h"
#include "utils.h"
#include "training.h"
#include <Windows.h>

using namespace std;

int main() {
	srand((unsigned int)time(nullptr));

	TrainingLog trainingLog;

	if (trainingLog.loadFromFile("dziennik.txt")) {
		cout << "\nWczytywanie...\n";
		Sleep(1000);
		system("cls");
	}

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

			case 5:
				handleDeleteTraining(trainingLog);
				break;

			case 0:
				break;
			
			default:
				system("cls");
				cout << "Niepoprawna opcja \n\n";
		}
		
	} while (choice != 0);

	if (trainingLog.saveToFile("dziennik.txt")) {
		cout << "\nZapisywanie...\n";
		Sleep(1000);
		cout << "\nZamykanie dziennika...\n";
	}
	else {
		system("cls");
		cout << "Wystapil blad podczas zapisywania.";
		Sleep(1500);
	}
	trainingLog.clearMemory();
	return 0;
}