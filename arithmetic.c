#include "apc.h"

int addNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1; //Point to last digit of operand1
    Dlist *temp2 = *tail2;//Point to last digit of operand2

    int sum = 0;
    int carry = 0;
    int digit = 0;

    while(temp1 != NULL || temp2 != NULL)//Traverse both lists from tail
    {
        sum = carry; //Initialize sum with carry

        if(temp1 != NULL)// Add digit from operand1
        {
            sum += temp1->data;
            temp1 = temp1->prev;
        }

        if(temp2 != NULL)// Add digit from operand2
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        digit = sum % 10;
        carry = sum / 10; //update carry

        insert_first(headR, tailR, digit);
    }

    if(carry) ///to insert remaining carry
    {
        insert_first(headR, tailR, carry);
    }

    return SUCCESS;
}



int subtractNumbers(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    // Pointers for traversing operands
    Dlist *num1;
    Dlist *num2;

    int compare;
    int borrow = 0;
    int value1;
    int value2;
    int answer;
    int is_negative = 0;

    compare = compare_lists(*head1, *head2);//Compare both operands 

    if(compare < 0)
    {
        is_negative = 1;
        num1 = *tail2;
        num2 = *tail1;
    }
    else
    {
        num1 = *tail1;
        num2 = *tail2;
    }

    while(num1 != NULL)//Perform subtractNumbers from tail
    {
        value1 = num1->data;
        value2 = (num2 != NULL) ? num2->data : 0;

        value1 = value1 - borrow;//Apply previous borrow

        if(value1 < value2)//Take borrow if required
        {
            value1 = value1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        answer = value1 - value2;// Calculate current digit

        insert_first(headR,tailR, answer);

        num1 = num1->prev;

        if(num2)
        {
            num2 = num2->prev;
        }
    }

    remove_leading_zeros(headR);//Remove leading zeros from result 

    if(is_negative)//Print negative sign if result is negative
    {
        printf("-");
    }

    return SUCCESS;
}




int multiplyNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Pointers to traverse operands
    Dlist *temp1;
    Dlist *temp2;

    Dlist *headr1 = NULL;// First partial product list
    Dlist *tailr1 = NULL;

    Dlist *headr2 = NULL;// Second partial product list
    Dlist *tailr2 = NULL;

    int count = 0;
    int carry;
    int res;

    temp2 = *tail2;//Start from LSB of operand2

    while(temp2)//Traverse operand2
    {
        temp1 = *tail1;
        carry = 0;
        if(count > 0)//Add required zeros for place value
        {
            for(int i = 0; i < count; i++)
            {
                insert_first(&headr2, &tailr2, 0);
            }
        }

        while(temp1)//Multiply current digit with operand1
        {
            res = (temp2->data * temp1->data) + carry;

            carry = res / 10;//Extract carry

            if(count == 0)// Store current digit
            {
                insert_first(&headr1,&tailr1,res % 10);
            }
            else
            {
                insert_first(&headr2,&tailr2,res % 10);
            }

            temp1 = temp1->prev;
        }

        if(carry) //Insert remaining carry
        {
            if(count == 0)
            {
                insert_first(&headr1, &tailr1, carry);
            }
            else
            {
                insert_first(&headr2, &tailr2, carry);
            }
        }

        if(count >= 1)
        {
            addNumbers(&headr1, &tailr1,&headr2,&tailr2,headR,tailR);

            delete_list(&headr1, &tailr1);
            delete_list(&headr2, &tailr2);

            headr1 = *headR;
            tailr1 = *tailR;

            *headR = NULL;
            *tailR = NULL;
        }

        count++;

        temp2 = temp2->prev;
    }

    *headR = headr1;
    *tailR = tailr1;

    return SUCCESS;
}




int divideNumbers(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    //Temporary result list
    Dlist *headr = NULL;
    Dlist *tailr = NULL;

    int count = 0;// Quotient counter
    if((*head2)->data == 0 && (*head2)->next == NULL)
    {
        printf("ERROR : divideNumbers by zero\n");
        return FAILURE;
    }

    while(compare_lists(*head1, *head2) >= 0)
    {
        headr = NULL;
        tailr = NULL;
        subtractNumbers(head1,tail1,head2,tail2,&headr,&tailr);

        delete_list(head1, tail1);//Delete old dividend
        *head1 = headr;//Update dividend with subtractNumbers result
        *tail1 = tailr;

        count++;// Increment quotient
    }

    return count;
}


