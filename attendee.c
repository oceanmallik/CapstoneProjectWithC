#include <stdio.h>
#include <string.h>
#include "attendee.h"
#include "event.h"
#include "payment.h"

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
    scanf("%d", &targetID);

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

            // using ternary oparator so it prints paid/unpain instead of 1 or 0
            printf("Payment Status: %s\n", a.paid ? "Paid" : "Unpaid");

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

    int maxID = 0;
    Attendee a;

    // remembers the highest id
    while (fread(&a, sizeof(Attendee), 1, file) == 1)
    {
        if (a.participantID > maxID)
        {
            maxID = a.participantID;
        }
    }

    fclose(file);

    // returns next id to the highest id :)
    return maxID + 1;

}

// attendee info update
void update_attendee(void)
{
    // Open the file with Read Access
    FILE *file = fopen("attendees.dat", "rb");

    // checks if empty
    if (file == NULL)
    {
        printf("\nNo attendees found to update\n");
        return;
    }

    int targetID;
    int choice;
    char newText[100];

    printf("\nEnter Participant ID to update: ");
    scanf("%d", &targetID);


    printf("\nWhat information to update?\n");
    printf("1. Name\n");
    printf("2. Email\n");
    printf("3. Phone Number\n");
    printf("0. Back\n");
    printf("Enter Choice: \n");
    scanf("%d", &choice);


    switch (choice)
    {
        case 1:
            printf("Enter new name: \n");
            scanf(" %[^\n]", newText);
            break;
        case 2:
            printf("Enter new email: \n");
            scanf(" %[^\n]", newText);
            break;
        case 3:
            printf("Enter new Phone Number: \n");
            scanf(" %[^\n]", newText);
            break;
        case 0:
            fclose(file);
            return;
        default:
            printf("Invalid Input\n");
            fclose(file);
            return;
    }
    // using the temp file method
    // file open with write access
    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Error creating files. \n");
        fclose(file);
        return;
    }

    int found = 0;
    Attendee a;

    // Read everything and copy record to temp file
    while (fread(&a, sizeof(Attendee), 1, file) == 1)
    {
        if (a.participantID == targetID)
        {
            found = 1;
            switch (choice)
            {
            case 1:
                strcpy(a.name, newText);
                break;
            case 2:
                strcpy(a.email, newText);
                break;
            case 3:
                strcpy(a.phone, newText);
                break;
            }
        }


        fwrite(&a, sizeof(Attendee), 1, temp);
    }


    fclose(file);
    fclose(temp);


    if (found)
    {
        remove("attendees.dat");
        rename("temp.dat", "attendees.dat");
        printf("Participant ID %d updated successfully!. \n", targetID);
    }
    else
    {
        remove("temp.dat");
        printf("Participant ID %d not found. \n", targetID);
    }
}

// registration canceletion or deletion
void cancel_registration(void)
{
    // Part 1: removing the user from attendees.dat
    // Open the file with read access
    FILE *file = fopen("attendees.dat", "rb");

    // Checks if file is empty
    if (file == NULL)
    {
        printf("\nNo attendee found to cancel.\n");
        return;
    }

    // We cannot edit the main file, so temp file it is
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file \n");
        fclose(file);
        return;
    }

    int targetID;
    int found = 0;
    int eventID = 0;
    int wasPaid = 0;
    Attendee a;

    printf("\nEnter participant ID to cancel: ");
    scanf("%d", &targetID);

    // will read every record and copy except the target id
    while (fread(&a, sizeof(Attendee), 1, file) == 1)
    {
        // target found
        if (a.participantID == targetID)
        {
            found = 1;
            eventID = a.eventID;
            wasPaid = a.paid;
        }
        // not the target, so it saves to temp
        else
        {
            fwrite(&a, sizeof(Attendee), 1, temp);
        }
    }

    fclose(file);
    fclose(temp);

    // not found, so no changes
    if (!found)
    {
        remove("temp.dat");
        printf("\nParticipant ID %d not found. \n", targetID);
        return;
    }

    remove("attendees.dat");
    rename("temp.dat", "attendees.dat");

    // removes the payment record of the attendee
    remove_payment(targetID);

    // Part 2: giving back the seat
    // Only paid attendees were holding a seat
    FILE *eventFile = NULL;
    if (wasPaid)
    {
        eventFile = fopen("events.dat", "rb");
    }
    
    if (eventFile != NULL)
    {
        temp = fopen("temp.dat", "wb");
        if (temp == NULL)
        {
            printf("Error creating file.\n");
            fclose(eventFile);
            return;
        }
        Event e;
        
        // goes through full eventFile
        while (fread(&e, sizeof(Event), 1, eventFile) == 1)
        {
            // remaining seat increases cause attendee quits
            if (e.id == eventID)
            {
                e.remainingSeats++;
            }
            // writes them to a temp file
            fwrite(&e, sizeof(Event), 1, temp);
        }
        
        fclose(eventFile);
        fclose(temp);
        remove("events.dat");
        rename("temp.dat", "events.dat");
    }

    printf("Registration of participation ID %d cancelled!\n", targetID);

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
    a.paid = 0;

    if (e.registrationFee <= 0)
    {
        a.paid = 1;
    }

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

    if (!a.paid)
    {
        fclose(eventFile);
        printf("Attendee Registered! Pay the fee now. \n");
        return;
    }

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
        printf("3. Cancel Attendee Registration\n");
        printf("4. Update an Attendee\n");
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
            case 3:
                cancel_registration();
                break;
            case 4:
                update_attendee();
                break;
            default:
                break;
        }
    }
}