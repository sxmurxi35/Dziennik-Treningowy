#pragma once
#include "training.h"

void printMenu();

void trainingScreen(Training* training);
void exerciseScreen(Exercise* exercise);
void handleAddTraining(TrainingLog& trainingLog);
void handleAddExercise(Training* training);
void handleRandomExercise(const char* exercise);
void showTrainingExercises(Training& training);