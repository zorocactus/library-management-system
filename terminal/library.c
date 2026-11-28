#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#include"library.h"
#include"queue.h"
#include"stack.h"
 
void AddBook(BOOK newbook){
    FILE *file;
    BOOK book;
    char line[1000];
    bool stored;
    file = fopen("book.txt","r");
    if (file != NULL){
   
    newbook.availSTATUS = true;
    stored = false;
    while( fgets(line,sizeof(line),file) && !stored ) 
                                   { sscanf(line, "%d\t%s\t%s\t%d",&book.bookID, book.bookTITLE, book.authorNAME, (int*)&book.availSTATUS); 
                                            if(book.bookID == newbook.bookID )
                                                    {  stored = true; } } 
                                                        fclose(file);
                                            if ( stored == true){printf("The book is already stored in the library's inventory\n");return;}
                                                else{ file = fopen( "book.txt","a"); 
                                                fprintf(file,"\n%d %s %s %d",newbook.bookID,newbook.bookTITLE,newbook.authorNAME,newbook.availSTATUS);  
                                                          fclose(file);
        printf("The book has been succesfully added to the library's inventory\n");return; }}
        else {printf("error opening file\n");return;}}

        void ReadBOOKSFromFile() {
             FILE *file;
     file = fopen("book.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    BOOK book;
    char line[256];
    printf("The BOOKS stored in the library's inventory:\n");
    while (fgets(line, sizeof(line), file)) {
        // Parse the line into a BOOK structure
        sscanf(line, "%d %s %s %d", &book.bookID, book.bookTITLE, book.authorNAME, (int*)&book.availSTATUS);
        // Print the B
        printf("ID: %d, Title: %s, Author: %s, Available: %s\n", book.bookID, book.bookTITLE, book.authorNAME, book.availSTATUS ? "Yes" : "No");}
        fclose(file);return;}

        void BorrowBook(int USERID, char* username, int bookid, Queue *q) {
    FILE *file, *tempfile;
    BOOK bbook;
    USER user;
    char line[100];
    bool found = false;
    bool avail = false;
    

    user.userID = USERID;
    strcpy(user.name, username);
    user.requestBOOKID = bookid;

 
    file = fopen("book.txt", "r");
    if (file == NULL) {
         printf(" Unable to open the library's inventory"); return;
    }

  
    tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL) {
        fclose(file);
        printf(" Unable to create a temporary file"); return;
    }

   
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %d", &bbook.bookID, bbook.bookTITLE, bbook.authorNAME, (int*)&bbook.availSTATUS);

        if (bbook.bookID == user.requestBOOKID) {
            found = true;

            if (bbook.availSTATUS == true) {
                bbook.availSTATUS = false;  
                avail = true;
            }else{Enqueue(q, user);}
        }

        
        fprintf(tempfile, "%d %s %s %d\n", bbook.bookID, bbook.bookTITLE, bbook.authorNAME, bbook.availSTATUS);
    }

    fclose(file);
    fclose(tempfile);

    
    remove("book.txt");
    rename("temp.txt", "book.txt");

    if (found) {
        if (avail) {
            printf("The book has been successfully borrowed.\n");return;
        } else {
           printf("\nThe book is not available at the moment, you will be added to the borrow request queue.\n");return;
        }
    } 

   else { printf("The book was not found.\n"); return;}
}
void ProcessBorrowRequests(stack *s, Queue *q) {
    BOOK cbook;
    USER cuser;
    bool found;
    char line1[100], line2[100];

    // Check for valid stack and queue
     if (!q || !s) {
        printf("Invalid stack or queue.\n");
        return;
    }

     if (!q->head) {
        printf("The queue is empty, no processing..\n");
        return;
    }

     if (!s->top) {
        printf("The stack is empty.\n");
        return;
    }

    // Open necessary files
    FILE *tempstackfile = fopen("stemp.txt", "w");
     FILE *tempqueuefile = fopen("qtemp.txt", "w");
     FILE *stackfile = fopen("stack.txt", "r");
      FILE *queuefile = fopen("queue.txt", "r");

    if (!tempstackfile || !tempqueuefile || !stackfile || !queuefile) {
        printf("Error opening files.\n");
        if (tempstackfile) fclose(tempstackfile);
        if (tempqueuefile) fclose(tempqueuefile);
        if (stackfile) fclose(stackfile);
        if (queuefile) fclose(queuefile);
        return;
    }


    while (fgets(line1, sizeof(line1), queuefile)) {
        sscanf(line1, "%d %s %d", &cuser.userID, cuser.name, &cuser.requestBOOKID);
          found = false; rewind(stackfile);

        while (fgets(line2, sizeof(line2), stackfile)) {
           
            sscanf(line2, "%d %s %s %d", &cbook.bookID, cbook.bookTITLE, cbook.authorNAME, (int *)&cbook.availSTATUS);

            if ( cuser.requestBOOKID == cbook.bookID ) {
                if(cbook.availSTATUS == true){
                
                BorrowBook(cuser.userID, cuser.name, cuser.requestBOOKID, q);
                found = true;}
            } 
             if(!found)
                {fprintf(tempstackfile, "%d %s %s %d\n", cbook.bookID, cbook.bookTITLE, cbook.authorNAME, cbook.availSTATUS);}
            
        }

        // Write user back to temp queue file only if book not borrowed
        if (!found) {
            fprintf(tempqueuefile, "%d %s %d\n", cuser.userID, cuser.name, cuser.requestBOOKID);
        }
    }

    // Close all files
    fclose(queuefile);
    fclose(stackfile);
    fclose(tempqueuefile);
    fclose(tempstackfile);

    // Replace original files with temporary files
    remove("stack.txt");
    remove("queue.txt");
    rename("stemp.txt", "stack.txt");
    rename("qtemp.txt", "queue.txt");

   InitStack(s);
    stackfile = fopen("stack.txt", "r");
    if (stackfile) {
        char line[100];
        while (fgets(line, sizeof(line), stackfile)) {
            sscanf(line, "%d %s %s %d", &cbook.bookID, cbook.bookTITLE, cbook.authorNAME, (int *)&cbook.availSTATUS);
            Push(cbook, s);
        }
        fclose(stackfile);
    }
    InitQueue(q);

    queuefile = fopen("queue.txt", "r");
    if (queuefile) {
        char line[100];
        while (fgets(line, sizeof(line), queuefile)) {
            sscanf(line, "%d %s %d", &cuser.userID, cuser.name, &cuser.requestBOOKID);
            Enqueue(q, cuser);
        }
        fclose(queuefile);
    }

    printf("Borrow requests processed.\n"); return;
}


   void ReturnBook(BOOK book,stack* s,Queue* q)
   { FILE *file,*tempfile; 
    BOOK rbook;
    char line[100];


    file = fopen("book.txt","r");
    if( file == NULL){ printf("Unable to open the library's inventory ");return;}
    tempfile = fopen("temp.txt","a");
    if( tempfile == NULL){ fclose(file);  printf("Unable to open a temporary file ");    return;}

     while(fgets(line,sizeof(line),file))
     {  sscanf(line,"%d %s %s %d",&rbook.bookID,rbook.bookTITLE,rbook.authorNAME, (int*)&rbook.availSTATUS);
                       if(rbook.bookID == book.bookID)
                            { rbook.availSTATUS = true;  } else { AddBook(book);  };
                            fprintf(tempfile,"%d %s %s %d\n",rbook.bookID,rbook.bookTITLE,rbook.authorNAME,rbook.availSTATUS); };
            fclose(file);
            fclose(tempfile);
            remove("book.txt");
            rename("temp.txt","book.txt");  

            Push(book,s) ;
            printf("\nThe book has been returned.\n");
             return;


        }
            
             void SearchBook(char* booktitle)
              { FILE *file;
               BOOK sbook;
                char line[100];
                 bool found = false;
                  file = fopen("book.txt","r");
                   if (!file) { printf("Unable to open the library's inventory."); return; }
                    while (fgets(line, sizeof(line), file)) 
                    { sscanf(line, "%d %s %s %d", &sbook.bookID, sbook.bookTITLE, sbook.authorNAME, (int*)&sbook.availSTATUS);
                     if (strcmp(booktitle, sbook.bookTITLE) == 0) 
                     { found = true;
                      printf("Book ID : %d\n", sbook.bookID);
                       printf("Book Title : %s\n", sbook.bookTITLE); 
                       printf("Book Author : %s\n", sbook.authorNAME);
                        printf("Availability Status : %s\n", sbook.availSTATUS ? "Available" : "Not Available");
                         fclose(file);
                          return; } 
                          } 
                          fclose(file);
                           if (!found) {
                             printf("Book not found."); }  
                            } 
                            
            



                               
     
           int main() {
            
     stack returnedBooksStack;
      Queue borrowRequestQueue;
    InitStack(&returnedBooksStack);
     InitQueue(&borrowRequestQueue);
     loadQueue(&borrowRequestQueue);
     loadStack(&returnedBooksStack);
     

    int choice;
    USER currentUser;
    printf("-Enter your User ID: ");
    scanf("%d", &currentUser.userID);
    do{ if( currentUser.userID < 1) { printf( "--Please enter a positive user ID: "); scanf("%d",&currentUser.userID);}}while( currentUser.userID < 1);
    printf("-Enter your Name (Please replace any spaces with '_'): ");
    scanf(" %s", currentUser.name);
    

    do {
        printf("\nLibrary Management System\n");
        printf("1. Add New Book\n");
        printf("2. Borrow Book\n");
        printf("3. Return Book\n");
        printf("4. Process Borrow Requests\n");
        printf("5. View Recently Returned Books\n");
        printf("6. Display Borrow Request Queue\n");
        printf("7. Search for a Book\n");
        printf("8. Display the Library's Inventory\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        do{if(choice > 9 || choice < 1){ printf("--Please enter a number between 1 and 8: "); scanf("%d",&choice);}} while(choice > 9 || choice < 1);

        switch (choice) {
            case 1: {
                BOOK newBook;
               printf("-Enter Book ID: ");
                scanf("%d", &newBook.bookID); 
                 do{ if( newBook.bookID < 1) { printf( "--Please enter a positif user ID: "); scanf("%d",&newBook.bookID);}}while( newBook.bookID < 1);
                printf("-Enter Book Title (Please replace any spaces with '_'): ");
                scanf("%s", newBook.bookTITLE);
                printf("-Enter Author Name (Please replace any spaces with '_'): ");
                scanf("%s", newBook.authorNAME);
                AddBook(newBook);
                break;
            }
            case 2: {
                int bookID;
                printf("-Enter the Book ID you want to borrow: ");
                scanf("%d", &bookID);
                do{ if( bookID < 1) { printf( "--Please enter a positif user ID: "); scanf("%d",&bookID);}}while( bookID < 1);
                BorrowBook(currentUser.userID, currentUser.name, bookID, &borrowRequestQueue);
                break;
            }
            case 3: {
                BOOK bookToReturn;
                printf("-Enter the Book ID you are returning: ");
                scanf("%d", &bookToReturn.bookID);
                do{ if( bookToReturn.bookID < 1) { printf( " Please enter a positif user ID: "); scanf("%d",&bookToReturn.bookID);}}while( bookToReturn.bookID < 1);
                printf("-Enter Book Title (Please replace any spaces with '_'): ");
                scanf("%s", bookToReturn.bookTITLE);
                printf("-Enter Author Name (Please replace any spaces with '_'): ");
                scanf("%s", bookToReturn.authorNAME);
                ReturnBook(bookToReturn, &returnedBooksStack, &borrowRequestQueue);
                break;
            }
            case 4:
                ProcessBorrowRequests(&returnedBooksStack, &borrowRequestQueue);
                break;
            case 5:
                DisplayStack(&returnedBooksStack);
                break;
            case 6:
                DisplayQueue(&borrowRequestQueue);
                break;
            case 7: {
                char bookTitle[20];
                printf("-Enter the book title to search for (Please replace any spaces with '_'): ");
                scanf("%s", bookTitle);
                SearchBook(bookTitle);
                break;
            }
            case 8: 
                ReadBOOKSFromFile(); 
                break;
            case 9:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        saveQueue(&borrowRequestQueue); saveStack(&returnedBooksStack);
        
    } while (choice != 9);

    return 0;
}


             
        
    