#include <stdio.h>
#include "attendee.h"
#include "event.h"

int attendee_id_manager(void)
{
    // Opens the file with Read Access
    FILE *file = fopen("attendees.dat", "rb");

    // checks if the file is there
    if (file == NULL)
    {
        return 1;
    }

    // file returns value so it now finds the file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);

    // returns number of record = (file size / size of one attendee) + 1
    return (int)(size / sizeof(Attendee)) + 1;

}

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