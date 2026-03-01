#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "workout.h"

struct node;
typedef struct node Node;

struct node 
{
    char name[50];
    int sets;
    int reps;
    int weight;
    char date[50];
    Node* next;
};

struct workout
{
    Node* head;
};
typedef struct workout Workout;

WORKOUT workout_init_default(void)
{
    Workout* pWorkout = (Workout*)malloc(sizeof(Workout));
    if (pWorkout != NULL)
    {
        pWorkout->head = NULL;
    }
    return pWorkout;
}

void add_workout(WORKOUT hWorkout, const char* name, int sets, int reps, int weight, const char* date)
{ // creates a new node and adds it to the front of the list whenver the user adds a workout. 
    Workout* pWorkout = (Workout*)hWorkout;
    Node* pNewNode = (Node*)malloc(sizeof(Node));
    if (pNewNode == NULL)
    {
        printf("Memory allocation failed for new workout.\n");
        exit(1);
    }
    strncpy(pNewNode->name, name, 49); // as it is 0-49 indexes, which is 50 characters total. 
    pNewNode->name[49] = '\0';
    
    pNewNode->sets = sets; 
    pNewNode->reps = reps;
    pNewNode->weight = weight;
    
    strncpy(pNewNode->date, date, 49); 
    pNewNode->date[49] = '\0'; 
    
    pNewNode->next = pWorkout->head;
    pWorkout->head = pNewNode;
}

void delete_workout(WORKOUT hWorkout, const char* name)
{ // goes through the list and deletes the node with the matching name. 
    Workout* pWorkout = (Workout*)hWorkout;
    Node* current = pWorkout->head;
    Node* previous = NULL;

    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0)
        {
            if (previous == NULL)
            {
                pWorkout->head = current->next;
            }
            else
            {
                previous->next = current->next;
            }
            free(current);
            printf("Workout '%s' deleted.\n", name);
            return;
        }
        previous = current;
        current = current->next;
    }
    printf("Workout '%s' not found.\n", name);
}

void edit_workout(WORKOUT hWorkout, const char* name)
{ // goes through the list and finds the node with the matching name and prompts the user to edit. 
    Workout* pWorkout = (Workout*)hWorkout;
    Node* temp = pWorkout->head;

    while (temp != NULL)
    {
        if (strcmp(temp->name, name) == 0)
        {
            printf("Editing workout '%s'\n", name);
            printf("Current sets: %d\n", temp->sets);
            printf("Current reps: %d\n", temp->reps);
            printf("Current weight: %d\n", temp->weight);

            int new_sets, new_reps, new_weight;

            printf("Enter new sets (or 0 to keep current): ");
            scanf("%d", &new_sets);
            if (new_sets != 0) temp->sets = new_sets;

            printf("Enter new reps (or 0 to keep current): ");
            scanf("%d", &new_reps);
            if (new_reps != 0) temp->reps = new_reps;

            printf("Enter new weight (or 0 to keep current): ");
            scanf("%d", &new_weight);
            if (new_weight != 0) temp->weight = new_weight;
            
            return; 
        }
        temp = temp->next;
    }
    printf("Workout not found, Check display workouts and type workout name correctly.\n");
}

void display_workout(WORKOUT hWorkout)
{ // goes throught the list and displays all workouts in the order they were added. 
    Workout* pWorkout = (Workout*)hWorkout;
    Node* temp = pWorkout->head;

    if (temp == NULL)
    {
        printf("No workouts to display.\n");
        return;
    }

    printf("\n    Workouts    \n");
    while (temp != NULL)
    {
        printf("Name: %s | Sets: %d | Reps: %d | Weight: %d | Date: %s\n", temp->name, temp->sets, temp->reps, temp->weight, temp->date);
        temp = temp->next;
    }
}

void workout_save_to_file(WORKOUT hWorkout, const char* filename)
{ // goes through the list and saves all workouts to a .txt file
    Workout* pWorkout = (Workout*)hWorkout;
    Node* temp = pWorkout->head;

    FILE* fp = fopen(filename, "a"); // opens in append mode to not erase previous enteries.
    if (fp == NULL)
    {
        printf("Failed to open file for saving.\n");
        return;
    }

    while (temp != NULL)
    {
        fprintf(fp, "Name: %s, Sets: %d, Reps: %d, Weight: %d, Date: %s\n", temp->name, temp->sets, temp->reps, temp->weight, temp->date);
        temp = temp->next;
    }
    fprintf(fp, "\n"); // new line after each session for neatness. 
    fclose(fp);
    printf("Saved to %s\n", filename);
}

void workout_destroy(WORKOUT* phWorkout)
{ // goes through the list and frees all the nodes and then frees the workout structure itself.
    if (phWorkout == NULL || *phWorkout == NULL) return;
    
    Workout* pWorkout = (Workout*)*phWorkout;
    Node* temp = pWorkout->head;
    Node* next;

    while (temp != NULL)
    {
        next = temp->next;
        free(temp);
        temp = next;
    }
    free(pWorkout);
    *phWorkout = NULL;
}