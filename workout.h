#ifndef WORKOUT_H
#define WORKOUT_H

typedef void* WORKOUT; // the opaque object pointer to the workout structure. 

WORKOUT workout_init_default(void);

void add_workout(WORKOUT hWorkout, const char* name, int sets, int reps, int weight, const char* date);

void delete_workout(WORKOUT hWorkout, const char* name);

void edit_workout(WORKOUT hWorkout, const char* name);

void display_workout(WORKOUT hWorkout);

void workout_save_to_file(WORKOUT hWorkout, const char* filename);

void workout_destroy(WORKOUT* phWorkout);

#endif 