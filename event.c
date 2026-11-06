#include <stdio.h>
#include<string.h>


void event_menu(void)
{
    int choice = -1;

    while (choice != 0)
    {
        printf("Event Menu\n");
        printf("1. Create Event\n");
        printf("2. Show All Events\n");
        printf("0. Back\n");

        printf("Enter coice: \n");

        scanf("%d", &choice);
        getchar(); // clears enter key for fgets function

        if (choice == 1)
        {
            printf("Will create event\n");
        }
        else if (choice == 2)
        {
            printf("Will Display all Events\n");
        }
        
    }
}