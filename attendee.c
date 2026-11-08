#include <stdio.h>
#include "attendee.h"
#include "event.h"

void search_attendee(void)
{
    // Opens the file with Read Access
    FILE *file = fopen("attendees.dat", "rb");

    // Checks if the file is there
    if (file == NULL)
    {
        printf("\nNo attendees found. \n");
        return;
    }

    int targetID;
    int found = 0;
    Attendee a;

    printf("\nEnter Event ID to view: ");
    scanf("&d", &targetID);

    // Reads all but prints the matching
    while (fread(&a, sizeof(Attendee), 1, file) == 1)
    {
        if (a.eventID == targetID)
        {
            if (!found)
            {
                printf("\nAttendees of Event ID %d\n", targetID);
            }


            printf("\nParticipant ID: %d\n", a.participantID);
            printf("Name: %s\n", a.name);
            printf("Email: %s\n", a.email);
            printf("Phone: %s\n", a.phone);

            found = 1;
        }
    }

    fclose(file);


    if (!found)
    {
        printf("\nNo attendees registed for Event ID %d\n", targetID);
    }
}

// Checks available ID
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

// Yeah, registers
void register_attendee(void)
{
    // Opens the file with Read and Write access
    FILE *eventFile = fopen("events.dat", "rb+");

    // Checks if the file is empty or not
    if (eventFile == NULL)
    {
        printf("\nNo events found, first try creating an event. ");
        return;
    }

    int targetID;
    int found = 0;
    Event e;

    printf("\nEnter Event ID to register for: ");
    scanf("%d", &targetID);

    // checks if the event is real or not (existence)
    while (fread(&e, sizeof(Event), 1, eventFile) == 1)
    {
        if (e.id == targetID)
        {
            found = 1;
            break;
        }
    }

    // if id not found
    if (!found)
    {
        printf("\nEvent ID %d not found\n", targetID);
        fclose(eventFile);
        return;
    }

    // if event is full
    if (e.remainingSeats <= 0)
    {
        printf("\nThis event is full, sorry!\n");
        fclose(eventFile);
        return;
    }

    // Open file with Append to the end function
    FILE *file = fopen("attendees.dat", "ab");

    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");

        fclose(eventFile);
        return;
    }

    Attendee a;

    a.participantID = attendee_id_manager();
    a.eventID = targetID;

    printf("\nParticipant ID: %d\n", a.participantID);
    printf("Event: %s (Fee: ৳%.2f)\n", e.title, e.registrationFee);

    printf("Enter Name: \n");
    scanf(" %[^\n]", a.name);

    printf("Enter Email: \n");
    scanf(" %[^\n]", a.email);

    printf("Enter Phone: \n");
    scanf(" %[^\n]", a.phone);

    // Write the info to file
    fwrite(&a, sizeof(Attendee), 1, file);
    fclose(file);

    // Rewinds file to read from start
    rewind(eventFile);

    // using the temp file method here again from event.c
    // Open file with Write access
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(eventFile);
        return;
    }

    Event tempEvent;
    while (fread(&tempEvent, sizeof(Event), 1, eventFile) == 1)
    {
        if (tempEvent.id == targetID)
        {
            tempEvent.remainingSeats--;
        }

        fwrite(&tempEvent, sizeof(Event), 1, temp);
    }

    fclose(eventFile);
    fclose(temp);

    // deletes events.dat(old) and renames temp.dat to events.dat (new)

    remove("events.dat");
    rename("temp.dat", "events.dat");

    printf("Attendee Registered! \n");


}

void attendee_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("\nAttendee Menu\n");
        printf("1. Register an Attendee\n");
        printf("2. Search for an Attendee with Event ID\n");
        printf("0. Back\n");

        printf("Enter coice: \n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                register_attendee();
                break;
            case 2:
                search_attendee();
                break;
            default:
                break;
        }
    }
}