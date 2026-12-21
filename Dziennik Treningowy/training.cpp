#define _CRT_SECURE_NO_WARNINGS
#include "training.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>

bool Exercise::addSet(int repsInput, float weightInput) {
	if (repsInput <= 0 || weightInput < 0) {
		return false;
	}

	Set* newSetsArray = (Set*)malloc((setsCount + 1) * sizeof(Set));

	if (newSetsArray == nullptr) {
		return false;
	}

		for (int i = 0; i < setsCount; i++) {
			newSetsArray[i] = setsArray[i];
		}

		newSetsArray[setsCount].reps = repsInput;
		newSetsArray[setsCount].weight = weightInput;
		newSetsArray[setsCount].setId = setsCount + 1;

		if (setsArray != nullptr) {
			free(setsArray);
		}

		setsArray = newSetsArray;
		setsCount++;

		return true;
}

bool Training::addExercise(const char* exerciseNameInput) {
	if (exerciseNameInput == nullptr || exerciseNameInput[0] == '\0') {
		return false;
	}

	Exercise* newExercisesArray = (Exercise*)calloc(exercisesCount + 1, sizeof(Exercise));

	if (newExercisesArray == nullptr) {
		return false;
	}
	
	for (int i = 0; i < exercisesCount; i++) {
		newExercisesArray[i] = exercisesArray[i];
	}

	strcpy(newExercisesArray[exercisesCount].exerciseName, exerciseNameInput);
	newExercisesArray[exercisesCount].exerciseId = exercisesCount + 1;

	if (exercisesArray != nullptr) {
		free(exercisesArray);
	}

	exercisesArray = newExercisesArray;
	exercisesCount++;
	
	return true;
}

bool TrainingLog::addTraining(const char* trainingDateInput) {
	if (trainingDateInput == nullptr || trainingDateInput[0] == '\0') {
		return false;
	}
	
	Training* newTrainingsArray = (Training*)calloc(trainingsCount + 1, sizeof(Training));

	if (newTrainingsArray == nullptr) {
		return false;
	}

	for (int i = 0; i < trainingsCount; i++) {
		newTrainingsArray[i] = trainingsArray[i];
	}

	strcpy(newTrainingsArray[trainingsCount].trainingDate, trainingDateInput);
	newTrainingsArray[trainingsCount].trainingId = trainingsCount + 1;

	if (trainingsArray != nullptr) {
		free(trainingsArray);
	}

	trainingsArray = newTrainingsArray;
	trainingsCount++;

	return true;
	
}

void Exercise::clearMemory() {
	if (setsArray != nullptr) {
		free(setsArray);
		setsCount = 0;
		setsArray = nullptr;
	}
}

void Training::clearMemory() {
	if (exercisesArray != nullptr) {
		for (int i = 0; i < exercisesCount; i++) {
			exercisesArray[i].clearMemory();
		}

		free(exercisesArray);
		exercisesCount = 0;
		exercisesArray = nullptr;
	}
}

void TrainingLog::clearMemory() {
	if (trainingsArray != nullptr) {
		for (int i = 0; i < trainingsCount; i++) {
			trainingsArray[i].clearMemory();
		}

		free(trainingsArray);
		trainingsCount = 0;
		trainingsArray = nullptr;
	}
}

float Training::calculateTrainingVolume() {
	float trainingVolume = 0.0;
	if (exercisesArray != nullptr) {

		for (int i = 0; i < exercisesCount; i++) {
			for (int j = 0; j < exercisesArray[i].setsCount; j++) {
				trainingVolume += (exercisesArray[i].setsArray[j].reps * exercisesArray[i].setsArray[j].weight);
			}
		}
	}
	return trainingVolume;
}

float TrainingLog::calculateVolumeOverall() {
	float trainingVolume = 0.0;

	if (trainingsArray != nullptr) {
		for (int i = 0; i < trainingsCount; i++) {
			trainingVolume += trainingsArray[i].calculateTrainingVolume();
		}
	}
	return trainingVolume;
}

float TrainingLog::calculateVolumeOverall(const char* monthYear) {
	float trainingVolume = 0.0;

	if (trainingsArray != nullptr && monthYear != nullptr) {
		for (int i = 0; i < trainingsCount; i++) {
			if (strstr(trainingsArray[i].trainingDate, monthYear) != nullptr) {
				trainingVolume += trainingsArray[i].calculateTrainingVolume();
			}
		}
	}

	return trainingVolume;
}

Training* TrainingLog::findTraining(int trainingId) {
	Training* trainingPtr = nullptr;

	if (trainingsArray != nullptr) {
		for (int i = 0; i < trainingsCount; i++) {
			if (trainingsArray[i].trainingId == trainingId) {
				trainingPtr = &trainingsArray[i];
				break;
			}
		}
	}

	return trainingPtr;
}

Training* TrainingLog::findTraining(const char* trainingDate) {
	Training* trainingPtr = nullptr;

	if (trainingsArray != nullptr && trainingDate != nullptr) {
		for (int i = 0; i < trainingsCount; i++) {
			if (strcmp(trainingsArray[i].trainingDate, trainingDate) == 0) {
				trainingPtr = &trainingsArray[i];
				break;
			}
		}
	}

	return trainingPtr;
}


bool TrainingLog::saveToFile(const char* filename) {
	FILE* file = nullptr;

	if (fopen_s(&file, filename, "w") != 0 || file == nullptr) {
		return false;
	}

	fprintf(file, "%d\n", trainingsCount);

	for (int i = 0; i < trainingsCount; i++) {
		Training& training = trainingsArray[i];
		fprintf(file, "%s\n", training.trainingDate);
		fprintf(file, "%d\n", training.exercisesCount);

		for (int j = 0; j < training.exercisesCount; j++) {
			Exercise& exercise = training.exercisesArray[j];
			fprintf(file, "%s\n", exercise.exerciseName);
			fprintf(file, "%d\n", exercise.setsCount);

			for (int k = 0; k < exercise.setsCount; k++) {
				fprintf(file, "%d %.2f\n", exercise.setsArray[k].reps, exercise.setsArray[k].weight);
			}
		}
	}

	fclose(file);

	return true;
}

bool TrainingLog::loadFromFile(const char* filename) {
	FILE* file = nullptr;

	if (fopen_s(&file, filename, "r") != 0 || file == nullptr) {
		return false;
	}

	int trainingsToLoad = 0;
	if (fscanf_s(file, "%d", &trainingsToLoad) != 1) {
		fclose(file);
		return false;
	}

	for (int i = 0; i < trainingsToLoad; i++) {
		char trainingDate[11];
		if (fscanf_s(file, "%10s", trainingDate, (unsigned)sizeof(trainingDate)) != 1) {
			break;
		}

		if (!addTraining(trainingDate)) {
			break;
		}

		Training& currentTraining = trainingsArray[trainingsCount - 1];

		int exercisesToLoad = 0;
		if (fscanf_s(file, "%d", &exercisesToLoad) != 1) {
			break;
		}

		for (int j = 0; j < exercisesToLoad; j++) {
			char exerciseName[51];
			if (fscanf_s(file, " %50[^\n]", exerciseName, (unsigned)sizeof(exerciseName)) != 1) {
				break;
			}

			if (!currentTraining.addExercise(exerciseName)) {
				break;
			}

			Exercise& currentExercise = currentTraining.exercisesArray[currentTraining.exercisesCount - 1];

			int setsToLoad = 0;
			if (fscanf_s(file, "%d", &setsToLoad) != 1) {
				break;
			}

			for (int k = 0; k < setsToLoad; k++) {
				int reps = 0;
				float weight = 0.0;
				if (fscanf_s(file, "%d %f", &reps, &weight) != 2) {
					break;
				}

				currentExercise.addSet(reps, weight);
			}
		}
	}

	fclose(file);
	return true;
}

bool TrainingLog::deleteTraining(int trainingId) {
	if (trainingsArray == nullptr || trainingsCount <= 0) {
		return false;
	}

	int trainingIndex = -1;
	for (int i = 0; i < trainingsCount; i++) {
		if (trainingsArray[i].trainingId == trainingId) {
			trainingIndex = i;
			break;
		}
	}

	if (trainingIndex == -1) {
		return false;
	}

	if (trainingsCount == 1) {
		trainingsArray[0].clearMemory();
		free(trainingsArray);
		trainingsArray = nullptr;
		trainingsCount = 0;
		return true;
	}

	Training* newTrainingsArray = (Training*)calloc(trainingsCount - 1, sizeof(Training));
	if (newTrainingsArray == nullptr) {
		return false;
	}

	trainingsArray[trainingIndex].clearMemory();

	int newIndex = 0;
	for (int i = 0; i < trainingsCount; i++) {
		if (i == trainingIndex) continue;

		newTrainingsArray[newIndex] = trainingsArray[i];
		newTrainingsArray[newIndex].trainingId = newIndex + 1;
		newIndex++;
	}

	free(trainingsArray);
	trainingsArray = newTrainingsArray;
	trainingsCount--;

	return true;
}