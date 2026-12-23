#include "apc.h"

int substraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    //Compare numbers
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    Dlist *t1 = *head1;
    Dlist *t2 = *head2;

    Dlist *head = NULL;
    Dlist *tail = NULL;
    
    int sub;
    int barrow = 0;
    int flag = 0;
    int count1 = 0;
    int count2 = 0;

    //Count digits in first number
    while(t1 != NULL)
    {
        count1++;
        t1 = t1->next;
    }
    //Count digits in second number
    while(t2 != NULL)
    {
        count2++;
        t2 = t2->next;
    }

    //Compare digit count
    if(count1 > count2)
    {
        flag = 1;
    }
    else if(count1 < count2)
    {
        flag = -1;
    }
    else
    {
        //Same numberof digits: Compare digit by digit
        t1 = *head1;
        t2 = *head2;
    
       while(t1 != NULL && t2 != NULL)
       {
           if(t1->data > t2->data)
           {
              flag = 1;
              break;
           }
           else if(t1->data < t2->data)
           {
              flag = -1;
              break;
            }
            t1 = t1->next;
            t2 = t2->next; 
        }
    }  
    //If first number is smaller
    if(flag == -1)
    {
        temp1 = *tail2;
        temp2 = *tail1;
    }
    //Subtraction
    while(temp1 != NULL)
    {
        sub = temp1->data - barrow;

        if(temp2 != NULL)
        {
            sub = sub - temp2->data;
            temp2 = temp2->prev;
        }

        if(sub < 0)
        {
            sub = sub+10;
            barrow = 1;
        }
        else
        {
            barrow = 0;
        }

        //Create new node
        Dlist *new = malloc(sizeof(Dlist));
        if(new == NULL)
        {
            return FAILURE;
        }
        new->data = sub;
        new->prev = NULL;
        new->next = NULL;

        // Insert at beginning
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
        temp1 = temp1->prev;
    }
    //Remove Leading zeros
    while(head != NULL && head->data == 0 && head->next != NULL)
    {
        Dlist *temp = head;
        head = head->next;
        head->prev = NULL;
        free(temp);
    } 

    printf("Subtraction Result: ");

    //Print negative sign
    if(flag == -1)
    {
        printf("-");
    }
    print_list(head);
   
    return SUCCESS;

}


