#define _CRT_SECURE_NO_WARNINGS

#include "ui.h"
#include "utils.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cstdio>
#include <Windows.h>

using namespace std;

void printMenu() {
	cout << "Co chcesz zrobic? Wybierz opcje:" << "\n\n";
	cout << "\t 1. Dodac trening \n";
	cout << "\t 2. Wyszukac trening \n";
	cout << "\t 3. Zobaczyc objetosc treningowa \n";
	cout << "\t 4. Wylosowac cwiczenie \n";
	cout << "\t 5. Usunac trening \n";
	cout << "\t 0. Zamknac dziennik \n\n\n";
}

void handleAddTraining(TrainingLog& trainingLog) {
	system("cls");
	char trainingDate[11];
	cout << "Podaj date treningu (format DD-MM-YYYY) \n(kliknij Enter, aby ustawic aktualna systemowa date)\n";

	bool isValid = false;

	while (!isValid) {
		readLine(trainingDate, 11);
		bool isEmpty = (trainingDate[0] == '\0');
		bool isManual = isValidDate(trainingDate);

		if (isEmpty ^ isManual) {
			isValid = true;
		}
		else {
			cout << "Niepoprawna data. Sprobuj ponownie. (Data w formacie DD-MM-YYYY lub kliknij Enter): ";
		}
	}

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
		cout << "Wystapil blad podczas dodawania treningu.\n";
		Sleep(1500);
		system("cls");
	}
}

void handleAddExercise(Training& training) {
	system("cls");
	char exerciseName[51];
	cout << "Podaj nazwe cwiczenia: (max 50 znakow)\n";
	readLine(exerciseName, 51);

	if (training.addExercise(exerciseName)) {
		system("cls");
		cout << "Pomyslnie dodano cwiczenie: " << exerciseName << "\n";
		Sleep(1500);
		system("cls");
		char choice = '\0';
		do {
			cout << "Czy chcesz dodac do cwiczenia serie? (t/n)\n";

			cin >> choice;
			cin.ignore(1000, '\n');

			if (choice == 't') {
				exerciseScreen(&training.exercisesArray[training.exercisesCount - 1]);
			}
			else if (choice == 'n') {
				system("cls");
				break;
			}
			else {
				cout << "Niepoprawny wybor.\n";
				Sleep(1000);
				system("cls");
			}
		} while (choice != 't' && choice != 'n');
	}
	else {
		cout << "Blad podczas dodawania cwiczenia.\n";
		Sleep(1000);
		system("cls");
	}
}

void trainingScreen(Training* training) {
	if (training == nullptr) {
		return;
	}

	int choice = -1;

	do {
		cout << "TRENING #" << (*training).trainingId << " (" << training->trainingDate << ") --- Objetosc: " << training->calculateTrainingVolume() << "kg\n\n";
		cout << "Co chcesz zrobic?\n";
		cout << "\t 1. Dodac nowe cwiczenie\n";
		cout << "\t 2. Zobaczyc dodane cwiczenia\n";
		cout << "\t 0. Zakonczyc trening\n";

		choice = readInt();

		switch (choice) {
		case 1:
			handleAddExercise(*training);
			break;

		case 2:
			showTrainingExercises(*training);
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

void exerciseScreen(Exercise* exercise) {
	if (exercise == nullptr) {
		return;
	}
	system("cls");

	int sets = 0;

	cout << "Ile serii chcesz dodac?\n";
	sets = readInt();
	while (sets <= 0) {
		cout << "Ilosc serii musi byc wieksza od 0. Sprobuj ponownie.\n";
		sets = readInt();
	}

	float weight = 0.0;
	int reps = 0;
	int addedSets = 0;

	for (int i = 0; i < sets; i++) {
		system("cls");
		cout << exercise->exerciseName << ", seria #" << exercise->setsCount + 1 << "\n";
		cout << "Podaj ciezar:\n";
		weight = readFloat();
		while (weight < 0) {
			cout << "Ciezar nie moze byc ujemny. Sprobuj ponownie:\n";
			weight = readFloat();
		}

		cout << "Podaj ilosc powtorzen:\n";
		reps = readInt();
		while (reps <= 0) {
			cout << "Ilosc powtorzen musi byc wieksza od 0. Sprobuj ponownie:\n";
			reps = readInt();
		}

		if (!exercise->addSet(reps, weight)) {
			cout << "Blad podczas dodawania serii.\n";
			Sleep(1000);
			break;
		}
		else addedSets++;
	}
	system("cls");

	if (addedSets > 0) {
		cout << "Pomyslnie dodano serie do cwiczenia " << exercise->exerciseName << "!\n";
		Sleep(1500);
		system("cls");
	}
}

void showTrainingExercises(Training& training) {
	system("cls");

	if (training.exercisesCount == 0) {
		cout << "Nie ma cwiczen do wypisania\n";
		Sleep(1000);
		system("cls");
		return;
	}
	int choice = -1;

	do {
		system("cls");
		cout << "TRENING #" << training.trainingId << " (" << training.trainingDate << ") --- CWICZENIA\n\n";
		for (int i = 0; i < training.exercisesCount; i++) {
			Exercise& exercise = training.exercisesArray[i];
			cout << exercise.exerciseId << ". " << exercise.exerciseName << "\n";
			cout << "\tSerie:\n";
			if (exercise.setsCount != 0) {
				for (int j = 0; j < exercise.setsCount; j++) {
					cout << "\t" << exercise.setsArray[j].setId << ". " << "Powtorzenia: " << exercise.setsArray[j].reps << " | " << "Ciezar: " << exercise.setsArray[j].weight << "kg \n";
				}
			}
			else {
				cout << "\tBrak dodanych serii.\n";
			}
			cout << "\n";
		}
		cout << "\nWpisz '0', aby wyjsc z podgladu\n";
		choice = readInt();
	} while (choice != 0);
	system("cls");
}

void handleRandomExercise() {
	system("cls");
	cout << "Losowanie.\n";
	Sleep(250);
	system("cls");
	cout << "Losowanie..\n";
	Sleep(250);
	system("cls");
	cout << "Losowanie...\n";
	Sleep(250);

	const char* exercise = randomExercise();

	int choice = -1;
	do {
		system("cls");
		cout << "Wylosowane cwiczenie to:\n" << exercise << "\n\n";
		cout << "Wpisz '0', aby wyjsc\n";

		choice = readInt();
	} while (choice != 0);
	system("cls");

}

void handleVolume(TrainingLog& training) {
	system("cls");

	if (training.trainingsCount == 0) {
		cout << "Brak wpisanych treningow. \nNie ma danych do podliczenia.\n";
		Sleep(1500);
		system("cls");
		return;
	}

	int choice = -1;

	do {
		cout << "1. Objetosc wszystkich zapisanych treningow\n";
		cout << "2. Objetosc treningow w danym miesiacu\n";
		cout << "3. Tabela objetosci treningow\n";
		cout << "\n0. Powrot\n";

		choice = readInt();

		switch (choice) {
		case 1:
			system("cls");
			cout << "Calkowita objetosc treningowa: " << training.calculateVolumeOverall() << "kg\n\n";
			break;

		case 2: {
			system("cls");
			char monthYear[8];
			cout << "Podaj z jakiego miesiaca chcesz policzyc: (np. 01; 10; 01-2025)\n";
			readLine(monthYear, 8);
			if (strlen(monthYear) == 2) {
				char currentYear[6];
				time_t currentTime = time(nullptr);
				tm* localTime = localtime(&currentTime);
				strftime(currentYear, sizeof(currentYear), "-%Y", localTime);
				strcat(monthYear, currentYear);
			}

			system("cls");
			if (strlen(monthYear) == 7) {
				float trainingVolume = training.calculateVolumeOverall(monthYear);
				if (trainingVolume != 0) {
					cout << "Objetosc treningowa z " << monthYear << ": " << trainingVolume << "kg\n\n";
				}
				else {
					cout << "Brak wpisanych treningow lub serii w " << monthYear << "\n\n";
				}

			}
			else {
				cout << "Niepoprawny format miesiaca.\n\n";
			}
			break;
		}

		case 3: {
			system("cls");
			double** volumeTable = (double**)malloc(training.trainingsCount * sizeof(double*));

			if (volumeTable != nullptr) {
				for (int i = 0; i < training.trainingsCount; i++) {
					volumeTable[i] = (double*)calloc(2, sizeof(double));
					if (volumeTable[i] != nullptr) {
						volumeTable[i][0] = training.trainingsArray[i].trainingId;
						volumeTable[i][1] = training.trainingsArray[i].calculateTrainingVolume();
					}
				}

				int exitChoice = -1;
				do {
					system("cls");
					printf("|    ID    |   DATA   |    OBJETOSC    |\n");
					printf("----------------------------------------\n");
					for (int i = 0; i < training.trainingsCount; i++) {
						if (volumeTable[i] != nullptr) {
							printf("| %8d |%10s| %14.2f |\n", (int)volumeTable[i][0], training.trainingsArray[i].trainingDate, volumeTable[i][1]);
						}
					}

					cout << "\nAby wyjsc wpisz '0'\n";
					exitChoice = readInt();
				} while (exitChoice != 0);
				system("cls");

				for (int i = 0; i < training.trainingsCount; i++) {
					free(volumeTable[i]);
				}
				free(volumeTable);

			}

			break;
		}

		case 0:
			break;

		default:
			system("cls");
			cout << "Niepoprawna opcja\n\n";
			break;
		}

	} while (choice != 0);
	system("cls");

}

static void openTrainingById(TrainingLog& trainingLog) {
	int id = 0;

	cout << "\nPodaj ID treningu, aby go otworzyc (0 - powrot): ";
	id = readInt();

	if (id != 0) {
		Training* foundTraining = trainingLog.findTraining(id);
		if (foundTraining != nullptr) {
			system("cls");
			trainingScreen(foundTraining);
		}
		else {
			cout << "Brak treningu o takim ID\n";
			Sleep(1500);
			system("cls");

		}
	}
	else {
		system("cls");
	}
}

static int dateToInt(const char* date) {
	if (date == nullptr || strlen(date) != 10) {
		return 0;
	}
	int day = (date[0] - '0') * 10 + (date[1] - '0');
	int month = (date[3] - '0') * 10 + (date[4] - '0');
	int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');
	return year * 10000 + month * 100 + day;
}

static void sortResults(Training** results, int count, bool volume) {
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - 1 - i; j++) {
			bool shouldSwap = false;
			if (volume) {
				shouldSwap = results[j]->calculateTrainingVolume() > results[j + 1]->calculateTrainingVolume();
			}
			else {
				shouldSwap = dateToInt(results[j]->trainingDate) > dateToInt(results[j + 1]->trainingDate);
			}

			if (shouldSwap) {
				Training* temp = results[j];
				results[j] = results[j + 1];
				results[j + 1] = temp;
			}
		}
	}
}

static void showResultsWithSortingResult(Training** results, int count, TrainingLog& trainingLog, const char* title) {
	int choice = -1;

	do {
		system("cls");
		cout << title << "\n\n";
		for (int i = 0; i < count; i++) {
			cout << "TRENING #" << results[i]->trainingId << " (" << results[i]->trainingDate << ") | Cwiczenia: " << results[i]->exercisesCount << " | Objetosc: " << results[i]->calculateTrainingVolume() << "kg\n";
		}

		cout << "\n1. Sortuj rosnaco po dacie\n";
		cout << "2. Sortuj rosnaco po objetosci\n";
		cout << "3. Otworz trening\n";
		cout << "0. Powrot\n";

		choice = readInt();

		switch (choice) {
		case 1:
			sortResults(results, count, false);
			break;

		case 2:
			sortResults(results, count, true);
			break;

		case 3:
			openTrainingById(trainingLog);
			break;

		case 0:
			break;

		default:
			cout << "Niepoprawna opcja\n";
			Sleep(1000);
			break;
		}

	} while (choice != 0);
	system("cls");
}

void handleSearchTraining(TrainingLog& trainingLog) {
	system("cls");

	if (trainingLog.trainingsCount == 0) {
		cout << "Brak wpisanych treningow. \nNie ma czego szukac.\n";
		Sleep(1500);
		system("cls");
		return;
	}

	int choice = -1;
	do {
		cout << "WYSZUKIWARKA TRENINGOW\n\n";
		cout << "1. Wyszukaj po ID\n";
		cout << "2. Wyszukaj po dacie (DD-MM-YYYY)\n";
		cout << "3. Wyszukaj treningi z danym cwiczeniem\n";
		cout << "4. Wyswietl wszystkie treningi\n";
		cout << "0. Powrot\n";

		choice = readInt();

		switch (choice) {
		case 1: {
			system("cls");
			cout << "WYSZUKIWANIE PO ID\n\n";
			openTrainingById(trainingLog);
			break;
		}

		case 2: {
			system("cls");
			cout << "WYSZUKIWANIE PO DACIE\n\n";
			cout << "Podaj date treningu, ktory chcesz znalezc (DD-MM-YYYY): ";
			char date[11];
			readLine(date, 11);

			Training* foundTraining = nullptr;

			if (isValidDate(date)) {
				foundTraining = trainingLog.findTraining(date);
			}

			if (foundTraining == nullptr) {
				system("cls");
				cout << "WYSZUKIWANIE PO DACIE\n\n";
				cout << "Brak treningu o dacie " << date << "\n";
				Sleep(1500);
				system("cls");
			}
			else {
				system("cls");
				trainingScreen(foundTraining);
			}
			break;
		}

		case 3: {
			system("cls");
			cout << "WYSZUKIWANIE PO CWICZENIU\n\n";
			cout << "Podaj cwiczenie: ";

			char exercise[51];
			readLine(exercise, 51);
			if (exercise[0] == '\0') {
				cout << "Nie podano nazwy cwiczenia\n";
				Sleep(1500);
				system("cls");
				break;
			}

			Training** results = (Training**)malloc(trainingLog.trainingsCount * sizeof(Training*));

			if (results == nullptr) {
				break;
			}

			int foundCount = 0;
			for (int i = 0; i < trainingLog.trainingsCount; i++) {
				for (int j = 0; j < trainingLog.trainingsArray[i].exercisesCount; j++) {
					char* exerciseName = trainingLog.trainingsArray[i].exercisesArray[j].exerciseName;

					if (strstr(exerciseName, exercise) != nullptr) {
						results[foundCount] = &trainingLog.trainingsArray[i];
						foundCount++;
						break;
					}
				}
			}

			if (foundCount == 0) {
				system("cls");
				cout << "Nie znaleziono treningow z cwiczeniem '" << exercise << "'\n\n";
				Sleep(1500);
				system("cls");
			}
			else {
				showResultsWithSortingResult(results, foundCount, trainingLog, "WYNIKI WYSZUKIWANIA");
			}

			free(results);
			break;
		}

		case 4: {
			Training** results = (Training**)malloc(trainingLog.trainingsCount * sizeof(Training*));

			if (results == nullptr) break;

			for (int i = 0; i < trainingLog.trainingsCount; i++) {
				results[i] = &trainingLog.trainingsArray[i];
			}

			showResultsWithSortingResult(results, trainingLog.trainingsCount, trainingLog, "WSZYSTKIE TRENINGI");
			free(results);

			break;
		}

		case 0:
			break;

		default:
			system("cls");
			cout << "Niepoprawna opcja\n\n";
			break;
		}

	} while (choice != 0);
	system("cls");
}

void handleDeleteTraining(TrainingLog& trainingLog) {
	system("cls");

	if (trainingLog.trainingsCount == 0) {
		cout << "Brak wpisanych treningow. Nie ma czego usunac.\n";
		Sleep(1500);
		system("cls");
		return;
	}

	cout << "USUWANIE TRENINGU\n\n";

	for (int i = 0; i < trainingLog.trainingsCount; i++) {
		cout << "TRENING #" << trainingLog.trainingsArray[i].trainingId << " (" << trainingLog.trainingsArray[i].trainingDate << ") | Cwiczenia: " << trainingLog.trainingsArray[i].exercisesCount << "\n";
	}

	cout << "\nPodaj ID treningu do usuniecia (0 - powrot): ";
	int id = readInt();

	if (id == 0) {
		system("cls");
		return;
	}

	Training* foundTraining = trainingLog.findTraining(id);
	if (foundTraining == nullptr) {
		cout << "Brak treningu o takim ID\n";
		Sleep(1500);
		system("cls");
		return;
	}

	char confirm = '\0';
	do {
		cout << "Czy na pewno chcesz usunac trening? (t/n) ";
		cin >> confirm;
		cin.ignore(1000, '\n');

		if (confirm == 't') {
			if (trainingLog.deleteTraining(id)) {
				system("cls");
				cout << "Pomyslnie usunieto trening.\n";
			}
			else {
				cout << "Blad podczas usuwania treningu.\n";
			}

			Sleep(1500);
			system("cls");
		}
		else if (confirm == 'n') {
			system("cls");
			cout << "Anulowano usuwanie.\n";
			Sleep(1000);
			system("cls");
		}
		else {
			cout << "Niepoprawny wybor.\n";
		}
	} while (confirm != 't' && confirm != 'n');
}