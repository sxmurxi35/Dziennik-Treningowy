#include "utils.h"
#include <cstdlib>
#include <iostream>

using namespace std;

const char* randomExercise() {
	static const char* exercise[10] = { "Bench Press", "Overhead Press", "Bicep Curl", "Tricep Pushdown", "Leg Extension", "Deadlift", "Squat", "Lat Pulldown", "Bent Over Row", "Dumbbell Fly"};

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