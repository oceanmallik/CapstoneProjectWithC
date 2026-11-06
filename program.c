#include<stdio.h>

int main()
{
    int coice;
    do
    {
        printf("EVENT MANAGEMENT SYSTEM\n");
        printf("Type any number from the list to enter\n");
        printf("1. Event Management (Add / Display)\n");
        printf("0. Exit Program\n");

        scanf("%d", &coice);

        switch(coice)
        {
            case 1:
                printf("Coming Soon here... \n");
                break;
            case 0:
                printf("Exiting Program. adiós!\n");
                break;
            default:
                printf("Invalid option, Sorry! Please choose 1 or 0. \n");
        }
    }
    while (coice != 0);

    return 0;
}