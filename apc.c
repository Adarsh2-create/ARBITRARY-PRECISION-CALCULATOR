/*Name:Adarsh
date:07/10/2025
discription:Abtratrory precision calculator
*/
#include "apc.h"
#include<stdlib.h>
#include<stdio.h>
#include <unistd.h>
#include<string.h>
void digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
    char*str1=argv[1];
    char*str2=argv[3];
    while(*str1)
    {
        int num=*str1-'0';
        insert_last(head1,tail1,num);
        str1++;
    }
    while(*str2)
    {
        int num=*str2-'0';
        insert_last(head2,tail2,num);
        str2++;
    }
}
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist*new=malloc(sizeof(Dlist));
    if(new==NULL)
    return FAILURE;
    if(*head==NULL && *tail==NULL)
    {
        new->prev=NULL;
        new->data=data;
        new->next=NULL;
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    else
    {
        new->prev=*tail;
        new->data=data;
        new->next=NULL;
        (*tail)->next=new;
        *tail=new;
        return SUCCESS;
    }
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    // Allocate new node
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL) // Empty list
    {
        *head = *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}
void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    // Skip leading zeros
    while (head && head->data == 0 && head->next != NULL)
        head = head->next;

    // Print each digit
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}
void scroll_banner()
{
   const char banner[] = "////////****++++++++------ARBITRARY PRECISION CALCULATOR-----++++++++****//////// ";
    int len = strlen(banner)+10;

    while (1)  // infinite loop
    {
        for (int i = 0; i < len; i++)
        {
            // Move cursor to start of line
            printf("\r");

            // Print the banner shifted by i positions
            for (int j = 0; j < len; j++)
            {
                putchar(banner[(i + j) % len]);
            }

            fflush(stdout);
            usleep(90000);  
        }
    }
}
