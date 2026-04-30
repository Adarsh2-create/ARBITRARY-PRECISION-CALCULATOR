/*Name:Adarsh
date:07/10/2025
discription:Abtratrory precision calculator
*/
#include "apc.h"
#include<stdlib.h>
#include<stdio.h>
#include<ctype.h>
#include <unistd.h>

int main(int argc,char*argv[])
{

	printf("\t\t\tYou should enter the following for respective operations \n");
	printf("\t\t\t::: enter + for addition, - for subtraction, '*' or x for multiplication and / for division:::\n");
	Dlist *head1=NULL, *tail1=NULL;
        Dlist *head2=NULL, *tail2=NULL; 
        Dlist *headR=NULL,*tailR=NULL;
if (argc != 4) 
	{
    printf("Usage: %s <num1> <operator> <num2>\n", argv[0]);
	printf("Enter 3 arguments along with ./a.out  like above \n");
    return 1;
}

	char operator=argv[2][0];
	
int count = 1; // will check argv[1] and argv[3]
char *verifier;

    while (count <= 2)
    {
        verifier = (count == 1) ? argv[1] : argv[3];

        while (*verifier)
        {
            if (!isdigit(*verifier))
            {
                printf("ERROR!: Enter only integer type digits as arguments in command line!\n");
				printf("Charectors or floating type decimal numbers are not allowed!\n");
                return 1;
            }
            verifier++;
        }
        count++;
	}
	


		switch (operator)
		{
			case '+':
				/* call the function to perform the addition operation */
				digit_to_list(&head1,&tail1,&head2,&tail2,argv);
                addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				printf("Result:%s %s %s = ",argv[1],argv[2],argv[3]);
				print_list(headR);
				printf("\n");
				break;
			case '-':	
				/* call the function to perform the subtraction operation */
				digit_to_list(&head1,&tail1,&head2,&tail2,argv);
				printf("Result:%s %s %s = ",argv[1],argv[2],argv[3]);
				subtraction(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				//printf("Result:%s %s %s = ",argv[1],argv[2],argv[3]);
				print_list(headR);
				printf("\n");
				break;
			case '*':
			case 'x':	
				/* call the function to perform the multiplication operation */
				digit_to_list(&head1,&tail1,&head2,&tail2,argv);
				multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				printf("Result:%s %s %s = ",argv[1],argv[2],argv[3]);
				print_list(headR);
				printf("\n");
				break;
			case '/':	
				/* call the function to perform the division operation */
				digit_to_list(&head1,&tail1,&head2,&tail2,argv);
				division(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				printf("Result:%s %s %s = ",argv[1],argv[2],argv[3]);
				print_list(headR);
				printf("\n");
				break;
			default:
				printf("Invalid Input:-( Try again...\n");
				printf("You should enter only the following for respective operations \n");
				printf("enter + for addition, - for subtraction, '*' or x for multiplication and / for division\n");
		}
		scroll_banner();
	return 0;
}
