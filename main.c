/*
Name:Sahana Kwagali
Batch:int_26001B
Id:int26001_084
Date:21/06/2026
Project:APC -Arbitrary Precision Calculator
Description: 
 * This program reads two operands and one operator from the command line,
 * checks whether the input is valid, stores the operands in doubly linked
 * lists, and performs arithmetic operations such as addition, subtraction,
 * multiplication, and division on very large numbers.
*/
#include "apc.h"

/* Validate command line arguments */
int main(int argc, char *argv[])
{
    if(validate_cla(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

   
Dlist *head1 = NULL, *tail1 = NULL; // Operand 1 DLL pointers 
Dlist *head2 = NULL, *tail2 = NULL; //Operand 2 DLL pointers

int sign1 = 1; //Store sign of first operand
int sign2 = 1; //Store sign of second operand

char *ptr1 = argv[1]; //Pointer to first operand string
char *ptr2 = argv[3]; //Pointer to second operand string

if(*ptr1 == '-') //Check sign of first operand
{
    sign1 = -1;
    ptr1++;
}
else if(*ptr1 == '+')
{
    ptr1++;
}

if(*ptr2 == '-')//Check sign of second operand
{
    sign2 = -1;
    ptr2++;
}
else if(*ptr2 == '+')
{
    ptr2++;
}

create_list(ptr1, &head1, &tail1); //Create DLL for first operand
create_list(ptr2, &head2, &tail2);//Create DLL for second operand

printf("Operand1 : ");
print_list(head1);

printf("Operand2 : ");
print_list(head2);

Dlist *headR = NULL;
Dlist *tailR = NULL;
switch(argv[2][0])
{
   case '+': //addNumbers operation 
{
    if(sign1 == sign2)
    {
        addNumbers(&head1,&tail1,&head2,&tail2,&headR,&tailR);

        if(sign1 == -1)
        {
            printf("-");
        }
    }
    else
    {
        int cmp = compare_lists(head1, head2);

        subtractNumbers(&head1,&tail1,&head2,&tail2,&headR,&tailR);

        if(sign1 == -1 && cmp > 0)
            printf("-");

        if(sign2 == -1 && cmp < 0)
            printf("-");
    }

    print_list(headR);
    break;
}

    case '-': //subtractNumbers operation 
{
    if(sign1 != sign2)
    {
        addNumbers(&head1,&tail1,&head2,&tail2,&headR,&tailR);

        if(sign1 == -1)
        {
            printf("-");
        }
    }
    else
    {
        int cmp = compare_lists(head1, head2);

        subtractNumbers(&head1,&tail1,&head2,&tail2,&headR,&tailR);

        if(sign1 == 1)
        {
            if(cmp < 0)
                printf("-");
        }
        else
        {
            if(cmp > 0)
                printf("-");
        }
    }

    print_list(headR);
    break;
}
        
   case 'x': //multiplyNumbers operation

    multiplyNumbers(&head1,&tail1, &head2, &tail2, &headR, &tailR);

    if(sign1 != sign2)
    {
        printf("-");
    }

    print_list(headR);

    break;

case '/': //divideNumbers operation
{
    int quotient;

    quotient = divideNumbers(&head1,&tail1,&head2,&tail2,&headR,&tailR);

    if(sign1 != sign2)
    {
        printf("-");
    }

    printf(" %d\n", quotient);

    break;
}
   
        return SUCCESS;
}
}