# Workout Tracker
A command-line workout logging application written in C. The program allows you to add, edit, delete, and display workouts, and saves your workout history to a file.

## Features
- Add workouts with name, sets, reps, weight, and date, edit them, delete, view them.
- Saves workout history to "workout.txt" on exit, preserving all past sessions.
- Built using linked lists structure and opaque handle pattern (void*).

## Clone or Download the Project
Open your terminal and run: 
```bash 
git clone https://github.com/jeetpan1125/Workout-Tracker.git
cd Workout-Tracker
```

## How to Run (in terminal)
1. Compile the Program
```bash
gcc *.c -o tracker
```
2. Run the Program
```bash 
./tracker
```

## Files
- main.c – main program and user interface
- workout.c – linked list implementation and workout operations
- workout.h – header file
