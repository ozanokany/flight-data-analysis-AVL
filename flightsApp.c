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
    struct Flight *newFlight=(struct Flight*)malloc(sizeof(struct Flight));

    if (newFlight == NULL) {
        printf("Failed to allocate memory.\n");
        return NULL;
    }
    strcpy(newFlight->destination, destination);
    strcpy(newFlight->airline, airline);
    strcpy(newFlight->date, date);
    newFlight->miles = miles;
    newFlight->type = type;
    newFlight->next = NULL;

    t = InsertFlight(t, newFlight);
    return t;
}

struct AVLNode* loadFlights(char* fileName){
    struct AVLNode *myTree;
    myTree = CreateTree();

    char destination[50], airline[50], type, date[11];
    int miles;

    FILE *flightsFile = fopen(fileName, "r");

    if (flightsFile == NULL) {
        printf("Failed opening flights file.\n");
        exit(1);
    }
    while (fscanf(flightsFile,"%[^;];%[^;]; %c;%[^;];%d\n", destination, airline, &type,date, &miles)==5) {
        myTree = insertFlight(myTree, destination, airline, type, date, miles);
    }
    fclose(flightsFile);
    return myTree;
}

void displayFlights(struct AVLNode* t){
    DisplayTree(t);
}

void infoFlights(struct AVLNode* t, char *destination){

    struct Flight *tmpflight = FindDestination(t, destination);

    if (tmpflight == NULL) {
        printf("There is no such flight with this destination.\n");
    }
    else {
        while (tmpflight != NULL) {
            PrintFlightDetails(tmpflight);
            tmpflight = tmpflight->next;
        }
    }
    /* Because the code make a binary search with FindDestination() complexity comes from that part is O(log n).n is number of nodes.
     In  print loop code go through all flights in the founded flight lets assume number of flights is k ,so the complexity comes from loop is O(k).
     In best case is code just do search ,and don't found a flight with that destination ,so it is O(log n)
     Worst case is we go through loop to ,so combination of two complexity is  O(log n+k) and this means complexity is O(log n+k)
     I don't there more simple way because I use all the functions to make it simpler.*/
}

struct Flight* findFurthestDestination(struct AVLNode* t){

    if (t==NULL) {
        return NULL;
    }
    struct Flight *max=NULL;
    max = t->data;

    struct Flight *leftmax=findFurthestDestination(t->left);
    struct Flight *rightmax=findFurthestDestination(t->right);

    if (leftmax != NULL && leftmax->miles > max->miles) {
        max = leftmax;
    }
    if (rightmax != NULL && rightmax->miles > max->miles) {
        max = rightmax;
    }
    return max;
}

void FurthestDestinations(struct AVLNode* t, struct Flight* highestMilesFlight){// In this code I go through all tree. Assume n is the number of the all nodes in tree there. So complexity from here is O(n)

    if (t!=NULL) {
        struct Flight *tmpflight = t->data;

        while (tmpflight != NULL) {
            if (highestMilesFlight->miles == tmpflight->miles) {
                PrintFlightDetails(t->data);
            }
            tmpflight = tmpflight->next;
        }
        FurthestDestinations(t->left, highestMilesFlight);
        FurthestDestinations(t->right, highestMilesFlight);
    }
    /*
     Again n is the number of the nodes in tree.
     I go through all flights that, in the flight lists of the nodes and assume every node has different number of flight like k1,k2,k3,...,kn ,but I will take a number S=k1+k2+...+kn to make it simpler.
     So traversing all flights with loop would give complexity O(S)
     But, I traverse the tree to it would give complexity  O(n) if I go through all.
     In best case I just traverse the tree and print one flight ,and it would give complexity O(n)
     But, In worst case I traverse every node in tree and every flight in every flight list ,and it would give combination of both coplexities
     ,so the complexity probably is O(n+S).
     I think it can became better because it is very big number ,but I couldn't find how.
    */
}
