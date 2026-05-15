#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avltree.h"


struct AVLNode* CreateTree(void)
{
        return NULL;
}

struct AVLNode* MakeEmptyTree(struct AVLNode* t)
{
    if (t != NULL)
    {
        MakeEmptyTree(t->left);
        MakeEmptyTree(t->right);
        while (t->data!=NULL)
            free(t->data);
        free(t);
    }
    return t;
}

struct AVLNode* InsertFlight(struct AVLNode* t, struct Flight* flight)
{
    int cmp=0;
    if (t == NULL) {
        t=malloc(sizeof(struct AVLNode));
        if (t == NULL) {
            printf("Out of memory space!!!\n");
            exit(1);
        }
        else{
            t->data=flight; t->height=0;
            t->left=t->right=NULL;
        }
    }
    else if (strcmp(flight->destination,t->data->destination)< 0) {

        t->left=InsertFlight(t->left, flight);

        if (AVLTreeHeight(t->left) - AVLTreeHeight(t->right) == 2) {
            if (flight->destination < t->data->destination)
                t = SingleRotateWithRight(t);
            else
                t = DoubleRotateWithLeft(t);
        }
    }
    else if (strcmp(flight->destination,t->data->destination) > 0) {

        t->right=InsertFlight(t->right, flight);

        if (AVLTreeHeight(t->right) - AVLTreeHeight(t->left) == 2) {
            if (flight->destination > t->data->destination)
                t = SingleRotateWithLeft(t);
            else
                t = DoubleRotateWithRight(t);
        }
    }

    else{
        t->data->next=flight;
    }

    t->height= Max(AVLTreeHeight(t->left), AVLTreeHeight(t->right)) + 1;

    return t;
}

//right rotation
struct AVLNode*  SingleRotateWithRight(struct AVLNode*  k2)
{
    struct AVLNode* temp=k2->left;
    k2->left = temp->right;
    temp->right = k2;

    k2->height=Max(AVLTreeHeight(k2->left),AVLTreeHeight(k2->right))+1;
    temp->height=Max(AVLTreeHeight(temp->left),AVLTreeHeight(temp->right))+1;

    return temp;
}

//left rotation
struct AVLNode*  SingleRotateWithLeft(struct AVLNode*  k1)
{
    struct AVLNode* temp=k1->right;
    k1->right = temp->left;
    temp->left = k1;

    k1->height=Max(AVLTreeHeight(k1->left),AVLTreeHeight(k1->right))+1;
    temp->height=Max(AVLTreeHeight(temp->left),AVLTreeHeight(temp->right))+1;

    return temp;
}

//left and right rotation
struct AVLNode*  DoubleRotateWithLeft(struct AVLNode*  k3)
{

    k3->left=SingleRotateWithLeft(k3->left);
    k3 = SingleRotateWithRight(k3);

    return k3;
}

// right and left rotation
struct AVLNode*  DoubleRotateWithRight(struct AVLNode* k3)
{
    k3->right=SingleRotateWithRight(k3->right);
    k3 = SingleRotateWithLeft(k3);

    return k3;
}

int Max(int x, int y)
{
    if (x >= y)
        return x;
    else
        return y;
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
    if (t != NULL)
    {
        struct Flight *tmpflight = t->data;
        DisplayTree(t->left);
        while (tmpflight!=NULL) {
            PrintFlightDetails(tmpflight);
            tmpflight=tmpflight->next;
        }
        DisplayTree(t->right);
    }
}

void PrintFlightDetails(struct Flight* flight){
    printf("%s %s %c %s %d \n",
        flight->destination,
        flight->airline,
        flight->type,
        flight->date,
        flight->miles);
}

struct Flight* FindDestination(struct AVLNode *t, char *destination){

    if(t!=NULL) {
        int cmp=strcmp(destination,t->data->destination);

        if (cmp == 0)
            return t->data;
        else if (cmp < 0)
            return  FindDestination(t->left, destination);
        else
            return  FindDestination(t->right, destination);;
    }
    else
        return NULL;
}