/* A.Srinath
   Date: 01/12/2026
   Description: Developed an Arbitrary Precision Calculator using C and Doubly Linked Lists.
                Implemented arithmetic operations such as addition, subtraction, multiplication, 
                and division.Designed dynamic memory allocation to handle large numbers beyond 
                standard data type limits.Used data structures and pointers to perform efficient
                digit-by-digit calculations.*/

#include "apc.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    int i = 1;
    char ch;

    if(validate(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    ch = argv[2][0];

    //Create 1st Operand
    create_list(argv[i], &head1, &tail1);

    //Create 2nd Operand
    i=3;
    create_list(argv[i], &head2, &tail2);

    // Display Both Operands
    print_list(head1);
    print_list(head2);
    
    //Check operator
    switch (ch)
    {
        case '+' :
            addition(&head1, &tail1, &head2, &tail2);
            printf("Addition created succesfully\n");
            break;
        case '-' : 
            substraction(&head1, &tail1, &head2, &tail2);
            printf("Subtraction created succesfully\n");
            break;
        case 'x' :
            multiplication(&head1, &tail1, &head2, &tail2);
            printf("Multiplication created succesfully\n");
            break;
        case '/' :   
            division(&head1, &tail1, &head2, &tail2);
            printf("Division created succesfully\n");
            break;
        default:
            printf("Invalid operator\n");
            return FAILURE;    
                       
    }
     return SUCCESS;
    

}