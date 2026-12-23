#include "apc.h"

//Compare two numbers
int compare(Dlist *head1, Dlist *head2)
{
    int count1 = 0, count2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }
    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if(count1 > count2)
    {
        return 1;
    }
    if(count1 < count2)
    {
        return -1;
    }

    while(head1 != NULL)
    {
        if(head1->data > head2->data)
        {
            return 1;
        }
        if(head1->data < head2->data)
        {
            return -1;
        }
        head1 = head1->next;
        head2 = head2->next;
    }
    return 0;
}
//Check whether number is zero
int is_zero(Dlist *head)
{
    while(head != NULL)
    {
        if(head->data != 0)
        {
            return 0;
        }
        head = head->next;
    }
    return 1;
}

//Copy a linked list
int copy_list(Dlist *source, Dlist **head, Dlist **tail)
{
    while(source != NULL)
    {
        Dlist *new = malloc(sizeof(Dlist));
        
        if(new == NULL)
        {
            return FAILURE;
        }
        new->data = source->data;
        new->prev = *tail;
        new->next = NULL;
            
        if(*head == NULL)
        {
            *head = new;
        }
        else
        {
            (*tail)->next = new;
        }
        *tail = new;

        source = source->next;
    }
    return SUCCESS;
}
//Subtract second number from first number
void subtract_numbers(Dlist **head1, Dlist **tail1, Dlist *tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = tail2;

    int barrow = 0;
    int sub;

    while(temp1 != NULL)
    {
        sub = temp1->data - barrow;
        
        if(temp2 != NULL)
        {
            sub = sub - temp2->data;
        }

        barrow = 0;

        if(sub < 0)
        {
            sub = sub + 10;
            barrow = 1;
        } 
        temp1->data = sub;
        temp1 = temp1->prev;

        if(temp2 != NULL)
        {
            temp2 = temp2->prev;
        }
    }
    //Its removing leading zeros
    while(*head1 != NULL && (*head1)->data == 0 && (*head1)->next != NULL)
    {
        Dlist *temp = *head1;
        
        *head1 = (*head1)->next;
        (*head1)->prev = NULL;
        
        free(temp);
    }
    
    //Find the correct tail
    Dlist *temp = *head1;

    while(temp->next != NULL)
    {
        temp = temp->next;
    }
    *tail1 = temp;
}

//Increment quotient by one
void increment(Dlist **head, Dlist **tail)
{
    Dlist *temp = *tail;
    int carry = 1;
    int sum; 

    while(temp != NULL && carry != 0)
    {
        sum = temp->data + carry;

        temp->data = sum % 10;
        carry = sum / 10;

        temp = temp->prev;
    }

    if(carry != 0)
    {
       Dlist *new = malloc(sizeof(Dlist)); 

       if(new == NULL)
       {
          return;
       }
       new->data = carry;
       new->prev = NULL;
       new->next = *head;

       (*head)->prev = new;
       *head = new;
    }
}

//Multiply remainder by 10
int multiply_by_10(Dlist **head, Dlist **tail)
{
    if(is_zero(*head))
       return SUCCESS;

    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = 0;
    new->prev = *tail;
    new->next = NULL;

    (*tail)->next = new;
    *tail = new;

    return SUCCESS;

}

//Division Function
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    Dlist *rem_head = NULL;
    Dlist *rem_tail = NULL;

    Dlist *quo_head = NULL;
    Dlist *quo_tail = NULL;

    int i, digit;
    int decimal1 = 0, decimal2 = 0;

    //It check division by zero
    if(is_zero(*head2))
    {
        printf("Division by zero is not allowed\n");
        return FAILURE;
    }

    //it Create remainder list
    if(copy_list(*head1, &rem_head, &rem_tail) == FAILURE)
    {
        return FAILURE;
    }
    //it Create Quotient list with zero
    quo_head = malloc(sizeof(Dlist));

    if(quo_head == NULL)
    {
        return FAILURE;
    }
    quo_head->data = 0;
    quo_head->prev = NULL;
    quo_head->next = NULL;

    quo_tail = quo_head;

    //Its repeated subtraction
    while(compare(rem_head, *head2) >= 0)
    {
        subtract_numbers(&rem_head, &rem_tail, *tail2);

        increment(&quo_head, &quo_tail);

    }

    //Calculate two decimal places
   for(i = 0; i < 2; i++)
   {
        if(multiply_by_10(&rem_head, &rem_tail) == FAILURE)
          return FAILURE;

        digit = 0;

       while(compare(rem_head, *head2) >= 0)
       {
           subtract_numbers(&rem_head, &rem_tail, *tail2);
           digit++;
       }

        if(i == 0)
            decimal1 = digit;
        else
            decimal2 = digit;
    }
    
    printf("Division Result: ");
    //print_list(quo_head);

    while(quo_head != NULL)
    {
       printf("%d", quo_head->data);
       quo_head = quo_head->next;
    }

    if(decimal1 == 0 && decimal2 == 0)
    {
        printf("\n");
    }
    else
    {
        printf(".%d%d\n", decimal1, decimal2);
    }

    return SUCCESS;

}



