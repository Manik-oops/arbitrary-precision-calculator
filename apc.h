#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

//It is Double Linked List structure
typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;

/* Function declaration */
int create_list(char *str, Dlist **head, Dlist **tail);
void print_list(Dlist *head);

// Validation
int validate(int argc, char *argv[]);

//Arithamatic Functions
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);
int substraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);


#endif