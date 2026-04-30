#include "apc.h"
#include <stdio.h>

int division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    // Check divide by zero
    if (*head2 == NULL) 
    {
        printf("Error: Division by zero!\n");
        return FAILURE;
    }

    // If dividend < divisor → quotient = 0
    if (compare_lists(*head1, *head2) < 0) 
    {
        insert_first(headR, tailR, 0);
        return SUCCESS;
    }

    Dlist *dividend_ptr = *head1;
    Dlist *partial_Head = NULL, *partial_Tail = NULL;
    Dlist *quotient_Head = NULL, *quotient_Tail = NULL;

    // Step 1: Bring down digits one by one
    while (dividend_ptr)
    {
        // Append next digit to partial dividend
        insert_last(&partial_Head, &partial_Tail, dividend_ptr->data);

        // Remove leading zeros in partial dividend
        while (partial_Head && partial_Head->data == 0 && partial_Head->next)
            partial_Head = partial_Head->next;

        // Step 2: Find quotient digit (0–9)
        int q_digit = 0;
        while (compare_lists(partial_Head, *head2) >= 0)
        {
            // Subtract divisor
            Dlist *tmp_Head = NULL, *tmp_Tail = NULL;
            subtraction(&partial_Head, &partial_Tail, head2, tail2, &tmp_Head, &tmp_Tail);
            partial_Head = tmp_Head;
            partial_Tail = tmp_Tail;
            q_digit++;
        }

        // Step 3: Append quotient digit
        insert_last(&quotient_Head, &quotient_Tail, q_digit);

        // Move to next dividend digit
        dividend_ptr = dividend_ptr->next;
    }

    // Remove leading zeros from quotient
    while (quotient_Head && quotient_Head->data == 0 && quotient_Head->next)
        quotient_Head = quotient_Head->next;

    *headR = quotient_Head;
    *tailR = quotient_Tail;

    return SUCCESS;
}

