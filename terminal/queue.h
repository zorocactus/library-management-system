#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "library.h"

typedef struct Queuenode
{
    USER data;              // user data
    struct Queuenode *next; // Pointer to the next node
} QueueNode;

// Queue structure
typedef struct
{
    QueueNode *head; // Pointer to the front of the queue
    QueueNode *tail; // Pointer to the rear of the queue
} Queue;

void InitQueue(Queue *Q)
{
    Q->head = NULL;
    Q->tail = NULL;
}

void Enqueue(Queue *Q, USER newuser)
{
    if (!Q)
    {
        printf("Queue is NULL.\n");
        return;
    }

    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (!newNode)
    {
        printf("Memory error.\n");
        return;
    }

    newNode->data = newuser;
    newNode->next = NULL;

    if (Q->tail)
    {
        Q->tail->next = newNode; // Append to the end of the queue
    }
    else
    {
        Q->head = newNode; // If queue was empty, update head
    }
    Q->tail = newNode;
}

bool Dequeue(Queue *Q, USER user)
{
    if (!Q->head)
    {
        printf("Queue is empty. Cannot dequeue.\n");
        return false;
    }

    QueueNode *temp = Q->head;
    user = temp->data;      // Retrieve the book data
    Q->head = Q->head->next; // Move the front to the next node

    if (!Q->head)
    {
        Q->tail = NULL; // If queue is now empty, reset rear
    }

    free(temp);
    return true;
}

// Checks if the queue is empty by verifying if the head pointer is NULL.
bool IsQEmpty(Queue *Q)
{
    if (Q == NULL)
    {
        return true; // or handle the error as appropriate
    }
    return Q->head == NULL;
}

/* Function to view the user at the front of the queue.
It checks if the queue is valid and not empty, then prints the book details.
If valid, it prints the details of the book at the front.*/
void Front(Queue *Q)
{
    if (!Q)
    {
        printf("Queue pointer is null.\n");
        return;
    }
    if (!Q->head)
    {
        printf("Queue is empty.\n");
        return;
    }
    USER user = Q->head->data;
    printf("\nUser ID: %d, Name: %s, Requested Book ID: %d\n",
           user.userID, user.name, user.requestBOOKID);
}

void PrintUserInfo(USER user)
{
    if (user.name[0] == '\0' || user.userID < 0 || user.requestBOOKID < 0)
    {
        printf("Error: Invalid user ID or requested book ID.\n");
        return;
    }
    else
    {
        printf("User ID: %d, Name: %.49s, Requested Book ID: %d\n",
               user.userID, user.name, user.requestBOOKID);
    }
}

// Display all books in the queue
void DisplayQueue(Queue *Q)
{
    // Check if the queue pointer is NULL
    if (!Q)
    {
        printf("Invalid queue.\n");
        return;
    }
    QueueNode *current = Q->head;
    // Check if the queue is empty
    if (!current)
    {
        printf("The queue is empty.\n");
        return;
    }
    printf("\nBorrow Request Queue:\n");
    while (current)
    {
        USER user = current->data;
        PrintUserInfo(user);
        current = current->next;
    }
}
void saveQueue(Queue *q) {
     FILE *filequeue = fopen("queue.txt", "w");
    
      QueueNode *current;
      current = q->head; 
      while (current) {
         fprintf(filequeue, "%d %s %d\n", current->data.userID, current->data.name,current->data.requestBOOKID) ;
          current = current->next; } 
         fclose(filequeue); }

         void loadQueue(Queue* q) {
            
             FILE *filequeue = fopen("queue.txt", "r");
              if (!filequeue) return;
               USER user;
                BOOK book;
                char line[100];
                 while (fgets(line,sizeof(line),filequeue))
                    {sscanf(line, "%d %s %d", &user.userID,user.name,&user.requestBOOKID) ;
                        Enqueue(q, user); } fclose(filequeue);}