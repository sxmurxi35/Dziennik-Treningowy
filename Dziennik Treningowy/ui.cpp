#define _CRT_SECURE_NO_WARNINGS

#include "ui.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <Windows.h>

using namespace std;

void printMenu() {
	cout << "Co chcesz zrobic? Wybierz opcje:" << "\n\n";
	cout << "\t 1. Dodac trening \n";
	cout << "\t 2. Wyszukac trening \n";
	cout << "\t 3. Zobaczyc objetosc treningowa \n";
	cout << "\t 4. Wylosowac cwiczenie \n";
	cout << "\t 0. Zamknac dziennik \n\n\n";
}

void handleAddTraining(TrainingLog& trainingLog) {
	system("cls");
	char trainingDate[11];
	cout << "Podaj date treningu (format DD-MM-YYYY) \n(kliknij Enter, aby ustawic aktualna systemowa date)\n";
	cin.ignore();
	cin.getline(trainingDate, 11);
	if (trainingDate[0] == '\0') {
		time_t currentTime = time(nullptr);
		tm* localTime = localtime(&currentTime);
		strftime(trainingDate, sizeof(trainingDate), "%d-%m-%Y", localTime);
	}

	if (trainingLog.addTraining(trainingDate)) {
		system("cls");
		cout << "Pomyslnie dodano trening!\n";
		Sleep(1500);
		system("cls");
		trainingScreen(&trainingLog.trainingsArray[trainingLog.trainingsCount - 1]);
	}
	else {
		cout << "Wystapil blad podczas dodawania treningu.";
		Sleep(1500);
		system("cls");
	}
}

void trainingScreen(Training* training) {
	if (training == nullptr) {
		return;
	}

	int choice = -1;

	do {
		cout << "TRENING #" << (*training).trainingId << " (" << training->trainingDate << ")\n\n";
		cout << "Co chcesz zrobic?\n";
		cout << "\t 1. Dodac nowe cwiczenie\n";
		cout << "\t 2. Zobaczyc dodane cwiczenia\n";
		cout << "\t 0. Zakonczyc trening\n";

		cin >> choice;

		switch (choice) {
			case 1:
				break;

			case 2:
				break;

			case 0:
				cout << "Konczenie treningu...\n";
				Sleep(1000);
				system("cls");
				break;
			default:
				cout << "Niepoprawna opcja\n";
				Sleep(1500);
				system("cls");
				break;
		}

	} while (choice != 0);
}