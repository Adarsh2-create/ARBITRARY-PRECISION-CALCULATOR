#include "apc.h"
#include<stdlib.h>

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/* Definition goes here */
	
    // If any operand is zero
    if ((*head1 == NULL) || (*head2 == NULL))
    {
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    Dlist *temp2 = *tail2;  // Start from least significant digit of num2
    int pos = 0;            // Position shift counter

    // Result list initialized to 0
    insert_first(headR, tailR, 0);

    while (temp2)
    {
        Dlist *temp1 = *tail1;
        Dlist *partial_Head = NULL, *partial_Tail = NULL;
        int carry = 0;

        while (temp1)
        {
            int prod = temp1->data * temp2->data + carry;
            insert_first(&partial_Head, &partial_Tail, prod % 10);
            carry = prod / 10;
            temp1 = temp1->prev;
        }

        if (carry)
            insert_first(&partial_Head, &partial_Tail, carry);

        // Add zeros (shift based on position)
        for (int i = 0; i < pos; i++)
            insert_last(&partial_Head, &partial_Tail, 0);

        // Add this partial product to result
        Dlist *sum_Head = NULL, *sum_Tail = NULL;
        addition(headR, tailR, &partial_Head, &partial_Tail, &sum_Head, &sum_Tail);

        // Update result list
        *headR = sum_Head;
        *tailR = sum_Tail;

        temp2 = temp2->prev;
        pos++;
    }

    return SUCCESS;
}

