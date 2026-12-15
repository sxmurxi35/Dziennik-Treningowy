#include "utils.h"
#include <cstdlib>
#include <iostream>
#include <cstring>

using namespace std;

const char* randomExercise() {
	static const char exercise[10][30] = {"Bench Press", "Overhead Press", "Bicep Curl", "Tricep Pushdown", "Leg Extension", "Deadlift", "Squat", "Lat Pulldown", "Bent Over Row", "Dumbbell Fly"};

	int randomNumber = rand() % 10;

	return exercise[randomNumber];
}

int readInt() {
	int value = 0;
	bool isValid = false;

	while (!isValid) {
		cin >> value;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Niepoprawna liczba, sprobuj ponownie.\n";
		}
		else {
			cin.ignore(1000, '\n');
			isValid = true;
		}
	}

	return value;
}

float readFloat() {
	float value = 0.0;
	bool isValid = false;

	while (!isValid) {
		cin >> value;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Niepoprawna liczba, sprobuj ponownie\n";
		}
		else {
			cin.ignore(1000, '\n');
			isValid = true;
		}
	}

	return value;
}

void readLine(char* input, int size) {
	bool isValid = false;

	while (!isValid) {
		cin.getline(input, size);
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Za duzo znakow (maksymalna ilosc znakow: " << size - 1 << "). Wpisz ponownie: ";
		}
		else {
			isValid = true;
		}
	}
}

bool isValidDate(const char* date) {
	if (date == nullptr || strlen(date) != 10) {
		return false;
	}

	if (date[2] != '-' || date[5] != '-') {
		return false;
	}

	for (int i = 0; i < 10; i++) {
		if (i == 2 || i == 5) {
			continue;
		}

		if (date[i] < '0' || date[i] > '9') {
			return false;
		}
	}

	int day = (date[0] - '0') * 10 + (date[1] - '0');
	int month = (date[3] - '0') * 10 + (date[4] - '0');
	int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

	if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1970) {
		return false;
	}

	return true;
}