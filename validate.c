#include "apc.h"
#include "validate.h"
#include <ctype.h>

/* Validate operand */
int validate_operand(char *str)
{
    int i = 0;

    if(str[0] == '+' || str[0] == '-')
    {
        i++;

        if(str[i] == '\0')
        {
            return FAILURE;
        }
    }

    while(str[i] != '\0')
    {
        if(!isdigit(str[i]))
        {
            return FAILURE;
        }

        i++;
    }

    return SUCCESS;
}

/* Validate operator */
int validate_operator(char op)
{
    if(op == '+' || op == '-' || op == 'x' || op == '/')
    {
        return SUCCESS;
    }

    return FAILURE;
}

/* Validate command line arguments */
int validate_cla(int argc, char *argv[])
{
    /* Check argument count */
    if(argc != 4)
    {
        printf("ERROR: Invalid number of arguments\n");
        printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
        return FAILURE;
    }

    /* Validate operand1 */
    if(validate_operand(argv[1]) == FAILURE)
    {
        printf("ERROR: Invalid Operand1\n");
        return FAILURE;
    }

    /* Validate operator */
    if(validate_operator(argv[2][0]) == FAILURE)
    {
        printf("ERROR: Invalid Operator\n");
        return FAILURE;
    }

    /* Validate operand2 */
    if(validate_operand(argv[3]) == FAILURE)
    {
        printf("ERROR: Invalid Operand2\n");
        return FAILURE;
    }

    return SUCCESS;
}