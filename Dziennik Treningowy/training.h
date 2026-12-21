#pragma once

struct Set
{
	int setId;
	int reps;
	float weight;
};

struct Exercise
{
	int exerciseId;
	char exerciseName[51];
	int setsCount;
	Set* setsArray;

	bool addSet(int reps, float weight);

	void clearMemory();
};

class Training
{
public:
	int trainingId;
	char trainingDate[11];
	int exercisesCount;
	Exercise* exercisesArray;

	bool addExercise(const char* exerciseName);

	void clearMemory();

	float calculateTrainingVolume();
};

class TrainingLog {
public:
	int trainingsCount = 0;
	Training* trainingsArray = nullptr;

	bool addTraining(const char* trainingDate);
	
	void clearMemory();

	float calculateVolumeOverall();
	float calculateVolumeOverall(const char* monthYear);

	Training* findTraining(int trainingId);
	Training* findTraining(const char* trainingDate);

	bool saveToFile(const char* filename);
	bool loadFromFile(const char* filename);

	bool deleteTraining(int trainingId);
};