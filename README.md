# Workout Tracker
A command-line workout logging application written in C. The program allows you to add, edit, delete, and display workouts, and saves your workout history to a file.

## Features
- Add workouts with name, sets, reps, weight, and date
- Delete or edit existing workouts
- Display all logged workouts
- Saves workout history to "workout.txt" on exit, preserving all past sessions

## How to Run
1. Open the project in VS Code
2. Compile with gcc main.c workout.c -o workout_tracker
3. Run with ./workout_tracker
4. Follow the prompts

## Files
- main.c – main program and user interface
- workout.c – linked list implementation and workout operations
- workout.h – header file
