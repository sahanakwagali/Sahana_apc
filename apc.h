#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

int validate_cla(int argc, char *argv[]);
int validate_operand(char *str);
int validate_operator(char op);

typedef struct node //Dlist structure
{
    int data;
    struct node *prev;
    struct node *next;
}Dlist;


int insert_at_last(Dlist **head, Dlist **tail, int data);
int insert_first(Dlist **head, Dlist **tail, int data);

void create_list(char *str,Dlist **head,Dlist **tail);

void print_list(Dlist *head);

int insert_first(Dlist **head, Dlist **tail, int data);

int addNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR);

int subtractNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR);



int multiplyNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

int divideNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR);

void delete_list(Dlist **head,Dlist **tail);

int compare_lists(Dlist *head1, Dlist *head2);

void remove_leading_zeros(Dlist **headR);

int insert_first(Dlist **head, Dlist **tail,int data);
                

#endif