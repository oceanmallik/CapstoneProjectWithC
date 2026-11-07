#include <stdio.h>
#include "attendee.h"
#include "event.h"

void attendee_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("\nAttendee Menu\n");
        printf("1. Register an Attendee\n");
        printf("2. Search for an Attendee\n");
        printf("0. Back\n");

        printf("Enter coice: \n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Coming soon\n");
                break;
            case 2:
                printf("Coming soon\n");
                break;
            default:
                break;
        }
    }
}