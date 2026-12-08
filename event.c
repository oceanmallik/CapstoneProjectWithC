#include <stdio.h>
#include <string.h>
#include "event.h"

// generates next EventID
int id_manager(void)
{
    // Opens file with Read access
    FILE *file = fopen("events.dat", "rb");

    // if file is empty, it closes and returns 1 for use
    if (file == NULL)
    {
        return 1;
    }

    int maxID = 0;
    Event e;

    // Remembers highest id
    while (fread(&e, sizeof(Event), 1, file) == 1)
    {
        if (e.id > maxID)
        {
            maxID = e.id;
        }
    }

    fclose(file);

    // returns next id after the highest
    return maxID + 1;
}

// Creates new entry of events on events.dat file
void create_event(void)
{
    // Opens file with append binary access
    FILE *file = fopen("events.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");

        return;
    }

    Event e;
    // Assigns the next ID
    e.id = id_manager();

    // " %[^\n]" skips leading whitespace, then reads the whole line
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
    // Nobody gets registered at the beginning, all the seats remains available
    e.remainingSeats = e.seatCapacity;

    printf("Enter Staff Limit: \n");
    scanf("%d", &e.staffCapacity);
    // No employee is assigned at the beginning, all the staff slots remain available
    e.remainingStaff = e.staffCapacity;

    printf("Enter Registration Fee: \n");
    scanf("%lf", &e.registrationFee);

    // Writes the new entry to the file
    fwrite(&e, sizeof(Event), 1, file);
    fclose(file);

    printf("Event Recorded! \n");
}

// Existing event updater

void update_event(void)
{
    // Opens file with Read Access
    FILE *file = fopen("events.dat", "rb");

    // checks if file empty
    if (file == NULL)
    {
        printf("\nNo events found to update\n");
        return;
    }

    int targetID;
    int choice;
    char newText[200];
    double newFee = 0;
    int newCapacity = 0;
    int newStaff = 0;

    printf("\nEnter Event ID to update: ");
    scanf("%d", &targetID);

    printf("\nWhat information to update? \n");
    printf("1. Title\n");
    printf("2. Description\n");
    printf("3. Date and Time\n");
    printf("4. Venue\n");
    printf("5. Room\n");
    printf("6. Seat Capacity\n");
    printf("7. Registration Fee\n");
    printf("8. Staff Limit\n");
    printf("0. Back\n");

    printf("Enter Choice: \n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("Enter new title: \n");
        scanf(" %[^\n]", newText);
        break;
    case 2:
        printf("Enter new description: \n");
        scanf(" %[^\n]", newText);
        break;
    case 3:
        printf("Enter new date and time: \n");
        scanf(" %[^\n]", newText);
        break;
    case 4:
        printf("Enter new venue: \n");
        scanf(" %[^\n]", newText);
        break;
    case 5:
        printf("Enter new room: \n");
        scanf(" %[^\n]", newText);
        break;
    case 6:
        printf("Enter new seat capacity: \n");
        scanf("%d", &newCapacity);

        // Eliminates negative values
        if (newCapacity <= 0)
        {
            printf("Negative values not allowed. \n");
            fclose(file);
            return;
        }
        break;
    case 7:
        printf("Enter new registration fee: \n");
        scanf("%lf", &newFee);
        break;
    case 8:
        printf("Enter new staff limit: \n");
        scanf("%d", &newStaff);

        if (newStaff < 0)
        {
            printf("Negative values not allowed. \n");
            fclose(file);
            return;
        }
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
    // Opening file with Write access
    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(file);
        return;
    }

    int found = 0;
    Event e;
    int registered = 0;
    int tooSmall = 0;
    int assigned = 0;

    // Reads every record, copies, target gets new title
    while (fread(&e, sizeof(Event), 1, file) == 1)
    {
        if (e.id == targetID)
        {
            found = 1;
            // strcpy(e.title, newTitle);

            switch (choice)
            {
            case 1:
                strcpy(e.title, newText);
                break;
            case 2:
                strcpy(e.description, newText);
                break;
            case 3:
                strcpy(e.dateTime, newText);
                break;
            case 4:
                strcpy(e.venue, newText);
                break;
            case 5:
                strcpy(e.room, newText);
                break;
            case 6:
                registered = e.seatCapacity - e.remainingSeats;


                if (newCapacity < registered)
                {
                    // cannot go below the people already registered
                    tooSmall = 1;
                }
                else
                {
                    e.seatCapacity = newCapacity;
                    // remaining seats = new capacity - seats already taken
                    e.remainingSeats = newCapacity - registered;
                }

                break;
            case 7:
                e.registrationFee = newFee;
                break;
            case 8:
                assigned = e.staffCapacity - e.remainingStaff;

                if (newStaff < assigned)
                {
                    tooSmall = 1; //stops assigning already below assined staffs
                }
                else
                {
                    // adjusts slots so it matches both integers
                    e.staffCapacity = newStaff;
                    e.remainingStaff = newStaff - assigned;
                }

                break;
            }
        }

        // saves the files to temp file
        fwrite(&e, sizeof(Event), 1, temp);
    }

    fclose(file);
    fclose(temp);

    // deletes old events.dat file and renames temp.dat to events.dat
    if (found && !tooSmall)
    {
        remove("events.dat");
        rename("temp.dat", "events.dat");
        printf("Event ID %d updated successfully!\n", targetID);
    }
    else if (found && tooSmall)
    {
        remove("temp.dat");
        if (choice == 6)
        {
            printf("Cannot set %d cause %d attendees already registered. \n", newCapacity, registered);
        }
        else
        {
            printf("Cannot set %d cause %d staff already assigned. \n", newStaff, assigned);
        }
    }
    else
    {
        // this run if anything not found to change
        remove("temp.dat");
        printf("Event ID %d not found. \n", targetID);
    }
}

// Simply prints the event :)
void show_events(void)
{
    // Opens file with Read access
    FILE *file = fopen("events.dat", "rb");

    // Checks if file is empty or not
    if (file == NULL)
    {
        printf("\nNo Events here. \n");
        return;
    }

    Event e;

    printf("\nList of All Events\n");

    // &e means where to store data
    // sizeof(Event) means Event struct size
    // 1 is telling to read one event at a time
    // file tells where to read from, it reads from *file we opened before
    while (fread(&e, sizeof(Event), 1, file) == 1)
    {
        printf("\nEvent ID: %d\n", e.id);
        printf("Title: %s\n", e.title);
        printf("Description: %s\n", e.description);
        printf("Data/Time: %s\n", e.dateTime);
        printf("Venue: %s, Room: %s\n", e.venue, e.room);
        printf("Seats Available: %d/%d\n", e.remainingSeats, e.seatCapacity);
        printf("Staff Slots Available: %d/%d\n", e.remainingStaff, e.staffCapacity);
        printf("Registration Fee: ৳%.2f\n", e.registrationFee);
    }

    fclose(file);
}

void delete_event()
{
    // Opens the binary file with Read access
    FILE *file = fopen("events.dat", "rb");

    // If file empty
    if (file == NULL)
    {
        printf("\nNo events found to delete. ");
        return;
    }

    // We cannot edit the main file, so we make a temp file
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(file);
        return;
    }

    int targetID;
    int found = 0;
    Event e;

    printf("\nEnter Event ID to delete: ");
    scanf("%d", &targetID);

    // Reads every record 1 time, explained on create_event() function
    while (fread(&e, sizeof(Event), 1, file) == 1)
    {
        if (e.id == targetID)
        {
            // target id gets found
            found = 1;
        }
        else
        {
            // not gets found, continues to copy to temp file
            fwrite(&e, sizeof(Event), 1, temp);
        }
    }

    // Closes both files and says goodbye. :'(
    fclose(file);
    fclose(temp);

    if (found)
    {
        // deletes events.dat(old) and renames temp.dat to events.dat (new)
        remove("events.dat");
        rename("temp.dat", "events.dat");
        printf("Event ID %d deleted successfully!\n", targetID);
    }
    else
    {
        // Not deleted, so removes temp.dat
        remove("temp.dat");
        printf("Event ID %d not found. \n", targetID);
    }
}

// Searches for event
void search_event(void)
{
    // Opens binary file with Read Access
    FILE *file = fopen("events.dat", "rb");

    // Checks if the file is empty or not
    if (file == NULL)
    {
        printf("\nNo events found to search\n");
        return;
    }

    // Selects the type of search
    int searchType;
    printf("\nSearch from Events\n");
    printf("1. Search by ID\n");
    scanf("%d", &searchType);

    Event e;
    int found = 0;

    switch (searchType)
    {
    case 1:
    {
        int targetID;
        printf("Enter ID: \n");
        scanf("%d", &targetID);

        // Explained previously, scan records one by one until a match or end of file
        while (fread(&e, sizeof(Event), 1, file) == 1)
        {
            if (e.id == targetID)
            {
                printf("\nEvent Found\n");
                printf("\nEvent ID: %d\n", e.id);
                printf("Title: %s\n", e.title);
                printf("Description: %s\n", e.description);
                printf("Data/Time: %s\n", e.dateTime);
                printf("Venue: %s, Room: %s\n", e.venue, e.room);
                printf("Seats Available: %d/%d\n", e.remainingSeats, e.seatCapacity);
                printf("Staff Slots Available: %d/%d\n", e.remainingStaff, e.staffCapacity);
                printf("Registration Fee: ৳%.2f\n", e.registrationFee);
                found = 1;
                // found, so no need to read anymore
                break;
            }
        }

        // if no match found
        if (!found)
        {
            printf("\nEvent was not found, try again! \n");
        }
        break;
    }

    default:
        printf("Invalid search option. \n");
        break;
    }

    fclose(file);
}

// Main Menu Loop
void event_menu(void)
{
    int choice = -1;

    while (choice != 0)
    {
        printf("\nEvent Menu\n");
        printf("1. Create Event\n");
        printf("2. Show All Events\n");
        printf("3. Search an Event\n");
        printf("4. Update an Event\n");
        printf("5. Delete an Event\n");
        printf("0. Back\n");

        printf("Enter coice: \n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            create_event();
            break;
        case 2:
            show_events();
            break;
        case 3:
            search_event();
            break;
        case 4:
            update_event();
            break;
        case 5:
            delete_event();
            break;
        default:
            break;
        }
    }
}