#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2= *tail2;

    Dlist *head = NULL;
    Dlist *tail = NULL;
     
    int carry = 0;
    int sum;

    while(temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;
        if(temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }
        if(temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }
        carry = sum / 10;
        sum = sum % 10;

        //Create new node
        Dlist *new = malloc(sizeof(Dlist));

        if(new == NULL)
        {
            return FAILURE;
        }
        new->data = sum;
        new->prev = NULL;
        new->next = NULL;

        //Insert at beginning
        if(head == NULL)
        {
            head = new;
            tail = new;
        }
        else
        {
            new->next = head;
            head->prev = new;
            head = new;
        }
    }
    printf("Addition Result: ");
    print_list(head);
 
    return SUCCESS;
}