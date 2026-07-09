#include "apc.h"

void remove_leading_zeros(Dlist **headR)
{
    Dlist *temp;

    while((*headR)->data == 0 &&
          (*headR)->next != NULL)
    {
        temp = *headR;

        *headR = (*headR)->next;
        (*headR)->prev = NULL;

        free(temp);
    }
}