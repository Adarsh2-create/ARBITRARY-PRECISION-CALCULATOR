#include "apc.h"
#include<stdlib.h>

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	 Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    int carry = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        int s1 = (temp1 ? temp1->data : 0);
        int s2 = (temp2 ? temp2->data : 0);

        int sum = s1 + s2 + carry;
        carry = sum / 10;

        insert_first(headR, tailR, sum % 10);

        if (temp1) 
		temp1 = temp1->prev;
        if (temp2) 
		temp2 = temp2->prev;
    }

    if (carry)
    {
        insert_first(headR, tailR, carry);
    }

    return SUCCESS;
}
