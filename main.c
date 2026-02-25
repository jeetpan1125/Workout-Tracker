#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "workout.h"

void clear_buffer(void);

int main(int argc, char* argv[]) {

    WORKOUT myTracker = workout_init_default();
    if (myTracker == NULL) {
        printf("Failed to allocate memory.\n");
        return 1;
    }

    int choice = 0;
    char name[50], date[12];
    int sets, reps, weight;

    printf("Workout Tracker\n\n");

    while (choice != 5) 
    {
        printf("1. Add Workout\n");
        printf("2. Delete Workout\n");
        printf("3. Edit Workout\n");
        printf("4. Display Log\n");
        printf("5. Save and Exit\n");
        printf("Selection: ");

        if (scanf("%d", &choice) != 1) 
        {
            printf("Invalid input.\n");
            clear_buffer();
            continue;
        }
        clear_buffer(); 

        switch (choice) 
        {
            case 1:
                printf("Exercise Name: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = 0; 

                printf("Sets: ");
                scanf("%d", &sets);
                printf("Reps: ");
                scanf("%d", &reps);
                printf("Weight (lbs): ");
                scanf("%d", &weight);
                clear_buffer();

                printf("Date (MM/DD/YYYY): ");
                fgets(date, 12, stdin);
                date[strcspn(date, "\n")] = 0;

                add_workout(myTracker, name, sets, reps, weight, date);
                printf("Added\n");
                break;

            case 2:
                printf("Name to delete: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = 0;
                delete_workout(myTracker, name);
                break;

            case 3:
                printf("Name to edit: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = 0;
                edit_workout(myTracker, name);
                break;

            case 4:
                display_workout(myTracker);
                break;

            case 5:
                workout_save_to_file(myTracker, "workout.txt");
                printf("Program ended.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    }
    
    workout_destroy(&myTracker);
    return 0;
}

void clear_buffer(void)
{
    char c;
    
    scanf("%c", &c); // read first extra character
    while (c != '\n') // loop until newline is found
    {
        scanf("%c", &c); // keep reading and discarding character
    }
    printf("\n");
}
