#include "apc.h"

void create_list(char *str,Dlist **head,Dlist **tail)
{
    int i = 0;

    while(str[i] != '\0')
    {
        insert_at_last(head, tail, str[i] - '0');
        i++;
    }
}