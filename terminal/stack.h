#include <stdio.h>
#include <stdlib.h>
#include "library.h"
#include <stdbool.h>
#include <string.h>

typedef struct node
{
    BOOK data;
    struct node *next;
} node;
typedef struct stack
{
    node *top;
} stack;

void *InitStack(stack *s)
{
    if (s != NULL)
    {
        s->top = NULL;
    }
    return s;
}
void Push(BOOK newbook, stack *s)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = newbook;
    newNode->next = s->top;
    s->top = newNode;
}

void Pop(stack *s, BOOK book)
{
    if (s->top == NULL)
    {
        printf("There are no books available in this section");
    }
    else
    {
        node *temp=s->top;
        book = (s->top)->data;
        s->top = s->top->next;
        free(temp);
    }
}
bool IsSEmpty(stack *s)
{
    if (s->top == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void Top(stack *s)
{
    if (s->top == NULL)
    {
        printf("The stack is empty.\n");
        return;
    }

    printf("Book ID: %d\n", (s->top)->data.bookID);
    printf("Book title: %s\n", (s->top)->data.bookTITLE);
    printf("Author name: %s\n", (s->top)->data.authorNAME);
    printf("Available: %s\n", (s->top)->data.availSTATUS ? "Yes" : "No");
}
void DisplayStack(stack *s)
{
    if (s == NULL || s->top == NULL)
    {
        printf("The stack is empty.\n");
        return;
    }

    node *current = s->top;
    printf("Books in the stack:\n");
    while (current != NULL)
    {
        // Assuming BOOK has a field `title` of type `char*`
      printf("\nBook ID: %d\n", (current)->data.bookID);
    printf("Book title: %s\n", (current)->data.bookTITLE);
    printf("Author name: %s\n", (current)->data.authorNAME);
    printf("Available: %s\n", (current)->data.availSTATUS ? "Yes" : "No");
        current = current->next;
    }
}
void saveStack(stack* s) 
{ FILE *filestack = fopen("stack.txt", "w");

 node* current; 
 BOOK book;
 current = s->top;
 while (current) { 
    fprintf(filestack, "%d %s %s %d\n", current->data.bookID, current->data.bookTITLE, current->data.authorNAME, 1);
     current = current->next; }}

 void loadStack(stack* s)
  { FILE *filestack = fopen("stack.txt", "r");
   if (!filestack) return;
    BOOK book;
    char line[100];
     while (fgets(line,sizeof(line),filestack))
        {sscanf(line, "%d %s %s %d", &book.bookID, book.bookTITLE, book.authorNAME, (int*)&book.availSTATUS) ;
       Push(book,s); } 
      fclose(filestack); }    
     