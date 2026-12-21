#pragma once
#include "training.h"

void printMenu();

void trainingScreen(Training* training);
void exerciseScreen(Exercise* exercise);
void handleAddTraining(TrainingLog& trainingLog);
void handleAddExercise(Training& training);
void handleRandomExercise();
void showTrainingExercises(Training& training);
void handleVolume(TrainingLog& training);
void handleSearchTraining(TrainingLog& training);
void handleDeleteTraining(TrainingLog& trainingLog);