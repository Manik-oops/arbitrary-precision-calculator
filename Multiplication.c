#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2= *tail2;

    Dlist *head = NULL;
    Dlist *tail = NULL;
    Dlist *pos;
    Dlist *temp;

    int carry = 0;
    int mul, sum;
    int i = 0, j, k;

    //Count digits in first number
    temp1 = *head1;

    while(temp1 != NULL)
    {
        i++;
        temp1 = temp1->next;
    }
    //Count digits in second number
     temp2 = *head2;
     j = 0;

    while(temp2 != NULL)
    {
       j++;
       temp2 = temp2->next;
    }
    //Create result list with zeros
    for(k = 0; k < i + j; k++)   
    {     
        Dlist *new = malloc(sizeof(Dlist));
        if(new == NULL)
        {
            return FAILURE;
        }
        new->data = 0;
        new->prev = tail;
        new->next = NULL;

        //Insert at Beginning
        if(head == NULL)
        {
            head = new;
        }
        else
        {
            tail->next = new;
        }
        tail = new;
    }
    //Multiplication
    temp2 = *tail2;
    i = 0;
    
    while(temp2 != NULL)
    {
       temp1 = *tail1;
       carry = 0;
       j = 0;
       
       while(temp1 != NULL)
       {
            pos = tail;

            for(k = 0; k < i + j; k++)
            {
              pos = pos->prev;
            } 
            mul = temp1->data * temp2->data;

            sum = mul + carry + pos->data;

            pos->data = sum % 10;
            carry = sum / 10;

            temp1 = temp1->prev;
            j++;
  
       }
       //It will store remaining carry
       pos = tail;

       for(k = 0; k < i + j; k++)
       {
           pos = pos->prev;
       }
        
       while(carry != 0 && pos != NULL)
       {
           sum = pos->data + carry;

           pos->data = sum % 10;
           carry = sum / 10;

           pos = pos->prev;
       }  
       temp2 = temp2->prev;
       i++; 
    }
    //Remove leading zeros
    while(head != NULL && head->data == 0 && head->next != NULL)
    {
        temp = head;
        head = head->next;
        head->prev = NULL;
        free(temp);
    }
    printf("Multiplication Result: ");
    print_list(head);

    return SUCCESS;

}