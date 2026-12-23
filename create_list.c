#include "apc.h"

int create_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;
    while(str[i] != '\0')
    {
        Dlist *new = malloc(sizeof(Dlist));

        if(new == NULL)
        {
            return FAILURE;
        }
        new->data = str[i] - '0';
        new->prev = NULL;
        new->next = NULL;

        if(*head == NULL)
        {
            *head = new;
            *tail = new;
        }
        else
        {
            new->prev = *tail;
            (*tail)->next = new;
            *tail = new;
        }
        i++;
    }    
    return SUCCESS;
}