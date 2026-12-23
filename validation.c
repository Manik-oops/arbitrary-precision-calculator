#include "apc.h"

int validate(int argc, char *argv[])
{
   //Check argument count
    if(argc != 4)
    {
        printf("Usage: ./a.out <number1> <operator> <number2>\n");
        return FAILURE;
    }
    //Check operator
    if (argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != 'x' && argv[2][0] != '/')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }
    //Check first operand
    int i = 0;
    while(argv[1][i] != '\0')
    {
        if(argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Invalid first operand\n");
            return FAILURE;
        }
        i++;
    }
    //Check Second operand
    i = 0;
    while(argv[3][i] != '\0')
    {
        if(argv[3][i] < '0' || argv[3][i] > '9')
        {
            printf("Invalid second operand\n");
            return FAILURE;
        }
        i++;
    }
    return SUCCESS;
}
   






