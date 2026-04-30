#include "apc.h"
#include<stdlib.h>
#include<stdio.h>
/* Definition goes here */
int subtraction(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    int cmp = compare_lists(*head1, *head2);
    int negative = 0;

    if (cmp == 0) {
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    Dlist *big_Head, *big_Tail, *small_Head, *small_Tail;

    if (cmp > 0) {
         // head1 >= head2
        big_Head = *head1; big_Tail = *tail1;
        small_Head = *head2; small_Tail = *tail2;
    } else 
    {
        big_Head = *head2; big_Tail = *tail2;
        small_Head = *head1; small_Tail = *tail1;
        negative = 1;
    }

    // 🔽 Perform (big - small)

    Dlist *temp1 = big_Tail;
    Dlist *temp2 = small_Tail;
    int borrow = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        int d1 = (temp1 ? temp1->data : 0);
        int d2 = (temp2 ? temp2->data : 0);

        int diff = d1 - d2 - borrow;

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, diff);

        if (temp1) temp1 = temp1->prev;
        if (temp2) temp2 = temp2->prev;
    }

    // Remove leading zeros (e.g. 1000 - 999 → 0001)
    while (*headR && (*headR)->data == 0 && (*headR)->next)
        *headR = (*headR)->next;

    // Print negative sign if needed
    if (negative)
        printf("-");

    return SUCCESS;
}
int compare_lists(Dlist *head1, Dlist *head2)
{
    // compare lengths
    int len1 = 0, len2 = 0;
    Dlist *temp;

    for (temp = head1; temp; temp = temp->next) 
        len1++;
    for (temp = head2; temp; temp = temp->next) 
        len2++;

    if (len1 > len2) 
        return 1;
    if (len1 < len2) 
        return -1;

    // same length → compare digit by digit
    while (head1 && head2)
    {
        if (head1->data > head2->data) 
            return 1;
        if (head1->data < head2->data) 
            return -1;
        head1 = head1->next;
        head2 = head2->next;
    }
    return 0; // equal
}



