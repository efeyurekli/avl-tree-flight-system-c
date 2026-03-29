#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avltree.h"

struct AVLNode* loadFlights(char *fileName);
struct AVLNode* insertFlight(struct AVLNode* t, char *destination, char *airline, char type, char *date, int miles);
void infoFlights(struct AVLNode* t, char *destination);
void displayFlights(struct AVLNode* t);
struct Flight* findFurthestDestination(struct AVLNode* t);
void FurthestDestinations(struct AVLNode* t, struct Flight* highestMilesFlight);

int main (int argc, char **argv){

    struct AVLNode* myTree = NULL;
    int menuOption, flag = 1;

    if(argc == 1){
        printf("Please provide a file name: ");
        return 0;
    }

    myTree = loadFlights(argv[1]);

    printf("Welcome to data analysis @ Istanbul Airport\n");

    while (flag){
        printf("\n-------Menu-------\n"
               "(1)Insert flight\n"
               "(2)Display the full index of flights\n"
               "(3)Display the details of the flight\n"
               "(4)Display the furthest destination\n"
               "(5)Exit\n"
               "Enter your option:");
        scanf("%d", &menuOption);

        switch (menuOption) {

            case 1:{
                char destination[50], airline[50], type, date[11];
                int miles;

                printf("Please enter flight details:\n");
                printf("Destination: ");
                scanf(" %s", destination);
                printf("Airline: ");
                scanf(" %s", airline);
                printf("Type: ");
                scanf(" %c", &type);
                printf("Date: ");
                scanf(" %s", date);
                printf("Miles: ");
                scanf("%d", &miles);

                myTree = insertFlight(myTree, destination, airline, type, date, miles);
                printf("%s %s has been added successfully.\n", airline, destination);
                break;
            }
            case 2:{
                displayFlights(myTree);
                break;
            }
            case 3:{
                char destination[50];
                printf("Destination: ");
                scanf(" %s", destination);
                infoFlights(myTree,destination);
                break;
            }
            case 4:{
                printf("Detailed information of the furthest destination:\n");
                FurthestDestinations(myTree, findFurthestDestination(myTree));
                break;
            }
            case 5: {
                flag = 0;
                break;
            }
            default:{
                printf("Option %d can't be recognized.\n", menuOption);
            }
        }
    }

    myTree = MakeEmptyTree(myTree);
    return 0;
}

struct AVLNode* insertFlight(struct AVLNode* t, char *destination, char *airline, char type, char *date, int miles) {
    struct Flight *f = (struct Flight*)malloc(sizeof(struct Flight));
    if (f == NULL) return t;

    strcpy(f->destination, destination);
    strcpy(f->airline, airline);
    f->type = type;
    strcpy(f->date, date);
    f->miles = miles;
    f->next = NULL;

    return InsertFlight(t, f);
}

struct AVLNode* loadFlights(char *fileName){
    FILE *fp = fopen(fileName, "r");
    struct AVLNode *t = CreateTree();

    if (fp == NULL) {
        printf("File %s couldn't be opened.\n", fileName);
        return t;
    }

    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        char *dest = strtok(line, ";");
        char *airl = strtok(NULL, ";");
        char *typ  = strtok(NULL, ";");
        char *dat  = strtok(NULL, ";");
        char *mil  = strtok(NULL, ";");

        if (dest && airl && typ && dat && mil) {
            t = insertFlight(t, dest, airl, typ[0], dat, atoi(mil));
        }
    }

    fclose(fp);
    return t;
}

void displayFlights(struct AVLNode* t){
    DisplayTree(t);
}

void infoFlights(struct AVLNode* t, char *destination){
    struct Flight *head = FindDestination(t, destination);
    if (head == NULL) {
        printf("There is no available flight whose name is %s.\n", destination);
        return;
    }

    while (head != NULL) {
        PrintFlightDetails(head);
        head = head->next;
    }
}

struct Flight* findFurthestDestination(struct AVLNode* t){
    if (t == NULL) return NULL;

    struct Flight *bestLeft = findFurthestDestination(t->left);
    struct Flight *bestRight = findFurthestDestination(t->right);


    struct Flight *bestHere = NULL;
    struct Flight *cur = t->data;
    while (cur != NULL) {
        if (bestHere == NULL || cur->miles > bestHere->miles) bestHere = cur;
        cur = cur->next;
    }

    struct Flight *best = bestHere;
    if (bestLeft != NULL && (best == NULL || bestLeft->miles > best->miles)) best = bestLeft;
    if (bestRight != NULL && (best == NULL || bestRight->miles > best->miles)) best = bestRight;

    return best;
}

void FurthestDestinations(struct AVLNode* t, struct Flight* highestMilesFlight){
    if (t == NULL || highestMilesFlight == NULL) return;

    FurthestDestinations(t->left, highestMilesFlight);

    struct Flight *cur = t->data;
    while (cur != NULL) {
        if (cur->miles == highestMilesFlight->miles) {
            PrintFlightDetails(cur);
        }
        cur = cur->next;
    }

    FurthestDestinations(t->right, highestMilesFlight);
}
