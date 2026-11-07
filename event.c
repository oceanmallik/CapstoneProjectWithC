#include <stdio.h>
#include "event.h"

static int currentID = 1;

void create_event(void)
{
    FILE *file = fopen("events.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");

        return;
    }

    Event e;
    e.id = currentID++;

    printf("\nEvent ID: %d\n", e.id);

    printf("Enter Title: \n");
    scanf(" %[^\n]", e.title);

    printf("Enter Description: \n");
    scanf(" %[^\n]", e.description);
    
    printf("Enter Date and Time: \n");
    scanf(" %[^\n]", e.dateTime);
    
    printf("Enter Venue: \n");
    scanf(" %[^\n]", e.venue);
    
    printf("Enter Room: \n");
    scanf(" %[^\n]", e.room);

    printf("Enter Seat Capacity: \n");
    scanf("%d", &e.seatCapacity);
    e.remainingSeats = e.seatCapacity;

    printf("Enter Registration Fee: \n");
    scanf("%lf", &e.registrationFee);

    fwrite(&e, sizeof(Event), 1, file);
    fclose(file);

    printf("Event Recorded! \n");

}


void event_menu(void)
{
    int choice = -1;

    while (choice != 0)
    {
        printf("\nEvent Menu\n");
        printf("1. Create Event\n");
        printf("2. Show All Events\n");
        printf("0. Back\n");

        printf("Enter coice: \n");

        scanf("%d", &choice);
        getchar(); // clears enter key for fgets function

        if (choice == 1)
        {
            create_event();
        }
        else if (choice == 2)
        {
            printf("Will Display all Events\n");
        }
        
    }
}