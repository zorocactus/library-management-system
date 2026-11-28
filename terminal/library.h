#ifndef LIBRARY_H
#define LIBRARY_H
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

 
 typedef struct BOOK{
    int bookID;
    char bookTITLE[20];
    char authorNAME[20];
    bool availSTATUS;
 } BOOK;
 typedef struct USER{
    int userID;
    char name[50];
    int requestBOOKID;
 } USER;
 FILE *bookinventory;
 #endif // LIBRARY_H