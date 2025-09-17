/*
    Title: Queue List Implementation
    Functions: ...
    Author: Adrian Manalili
    Date: 09/17/2025
*/

#include <stdio.h> 
#include <stdlib.h> 

typedef struct node { 
    struct node* prevLink;
    char data;
    struct node* nextLink;
}ListType, *ListPtrType;

typedef struct { 
    ListPtrType first;
    ListPtrType last;
}QueueList;

ListPtrType CreateNode(char data);
void EnqueueList(QueueList* L, char data);
void DequeueList(QueueList* L);
void DisplayQueue(ListPtrType first);

int main(){
    QueueList A;
    A.first = NULL; 
    A.last = NULL; 
    int choice;
    char data;

    do {
        printf("\n[1]Enqueue [2]Dequeue [3]Display [4]Exit\n\n");
        printf("Enter choice: ");
        scanf("%d", &choice); 

        switch (choice){
            case 1: {
                printf("Enter data: ");
                scanf(" %c", &data);

                EnqueueList(&A, data);
                break;
            }
            case 2: {   
                DequeueList(&A);
                break;
            }
            case 3: {
                DisplayQueue(A.first);
                break;
            }
            case 4: { 
                printf("Program Exited Successfuly.\n");
                break;
            }
            default: {
                printf("Invalid Input!\n");
                break; 
            }
        }
    } while(choice != 4);

    return 0;
}

ListPtrType CreateNode(char data){
    ListPtrType newNode = (ListPtrType)malloc(sizeof(ListType));
    if (newNode == NULL){
        printf("Memory Allocation Failed!\n");
    } else {
        newNode->prevLink = NULL; 
        newNode->data = data;
        newNode->nextLink = NULL;
    }

    return newNode;
}

void EnqueueList(QueueList* L, char data){
    ListPtrType node = CreateNode(data);

    if (L->first == NULL){
        L->first = node;
        L->last = node;

        node->nextLink = node;
        node->prevLink = node;
    } else {
        node->prevLink = L->last;
        L->last->nextLink = node;
        L->last = node; 
        node->nextLink = L->first;
        L->first->prevLink = node;
    }
}

void DequeueList(QueueList* L){
    if (L->first == NULL){
        printf("List is already empty.\n");
    } else {
        ListPtrType temp = L->first;
        if (L->first == L->last){
            L->first = NULL;
            L->last = NULL;
        } else {
            
            L->first = L->first->nextLink;
            L->first->prevLink = L->last;
            L->last->nextLink = L->first;
        }
        free(temp);
    }
}

void DisplayQueue(ListPtrType first){
    if (first == NULL){
        printf("List is empty.\n");
    } else {
        ListPtrType trav = first;
        printf("List: ");
        do {
            printf("%c ", trav->data);
            trav = trav->nextLink;
        } while(trav != first);
    }
    printf("\n");
}