#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avltree.h"


struct AVLNode* CreateTree(void){
    return NULL;
}

struct AVLNode* MakeEmptyTree(struct AVLNode* t)
{
    if (t != NULL)
    {
        MakeEmptyTree(t->left);
        MakeEmptyTree(t->right);

        while (t->data != NULL) {
            struct Flight* tmp = t->data;
            t->data = t->data->next;
            free(tmp);
        }

        free(t);
    }
    return NULL;
}

struct AVLNode* InsertFlight(struct AVLNode* t, struct Flight* flight){
    if (t == NULL)
    {
        t = (struct AVLNode*)malloc(sizeof(struct AVLNode));
        if (t == NULL)
            printf("Out of memory space!!!\n");
        else
        {
            t->data = flight;
            t->height = 0;
            t->left = t->right = NULL;
            flight->next = NULL;
        }
    }
    else if (strcmp(flight->destination, t->data->destination) < 0)
    {
        t->left = InsertFlight(t->left, flight);

        if (AVLTreeHeight(t->left) - AVLTreeHeight(t->right) == 2)
            if (strcmp(flight->destination, t->left->data->destination) < 0)
                t = SingleRotateWithRight(t);
            else
                t = DoubleRotateWithLeft(t);
    }
    else if (strcmp(flight->destination, t->data->destination) > 0)
    {
        t->right = InsertFlight(t->right, flight);

        if (AVLTreeHeight(t->right) - AVLTreeHeight(t->left) == 2)
            if (strcmp(flight->destination, t->right->data->destination) > 0)
                t = SingleRotateWithLeft(t);
            else
                t = DoubleRotateWithRight(t);
    }
    else
    {
        /* same destination already exists -> add flight to linked list */
        struct Flight* cur = t->data;
        while (cur->next != NULL)
            cur = cur->next;

        cur->next = flight;
        flight->next = NULL;
    }

    t->height = Max(AVLTreeHeight(t->left), AVLTreeHeight(t->right)) + 1;
    return t;
}


struct AVLNode*  SingleRotateWithRight(struct AVLNode*  k2)
{
    struct AVLNode *k1 = k2->left;
    k2->left = k1->right;
    k1->right = k2;

    k2->height = Max(AVLTreeHeight(k2->left), AVLTreeHeight(k2->right)) + 1;
    k1->height = Max(AVLTreeHeight(k1->left), AVLTreeHeight(k1->right)) + 1;

    return k1;
}


struct AVLNode*  SingleRotateWithLeft(struct AVLNode*  k1)
{
    struct AVLNode *k2 = k1->right;
    k1->right = k2->left;
    k2->left = k1;

    k1->height = Max(AVLTreeHeight(k1->left), AVLTreeHeight(k1->right)) + 1;
    k2->height = Max(AVLTreeHeight(k2->left), AVLTreeHeight(k2->right)) + 1;

    return k2;
}


struct AVLNode*  DoubleRotateWithLeft(struct AVLNode*  k3)
{
    k3->left = SingleRotateWithLeft(k3->left);
    return SingleRotateWithRight(k3);
}


struct AVLNode*  DoubleRotateWithRight(struct AVLNode* k3)
{
    k3->right = SingleRotateWithRight(k3->right);
    return SingleRotateWithLeft(k3);
}

int Max(int x, int y)
{
    int max;
    if (x > y){
        max = x;
        }
    else{
        max = y;
        }
    return max;
}

int AVLTreeHeight(struct AVLNode* t)
{

    if (t == NULL)
        return -1;
    else
        return t->height;
}

void DisplayTree(struct AVLNode* t)
{
    if (t == NULL) return;

    DisplayTree(t->left);

    // print all flights in this destination (linked list)
    struct Flight *cur = t->data;
    while (cur != NULL) {
        PrintFlightDetails(cur);
        cur = cur->next;
    }

    DisplayTree(t->right);
}

void PrintFlightDetails(struct Flight* flight){
    if (flight == NULL) return;
    printf("%s %s %c %s %d\n",
           flight->destination,
           flight->airline,
           flight->type,
           flight->date,
           flight->miles);
}

struct Flight* FindDestination(struct AVLNode *t, char *destination){
    if (t == NULL) return NULL;

    if (strcmp(destination, t->data->destination) < 0)
        return FindDestination(t->left, destination);
    else if (strcmp(destination, t->data->destination) > 0)
        return FindDestination(t->right, destination);
    else
        return t->data;
}