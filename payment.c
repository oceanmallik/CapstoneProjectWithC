#include <stdio.h>
#include "payment.h"
#include "attendee.h"
#include "event.h"

// Checks how much an attendee has paid so far
double paid_amount(int participantID)
{
    // Opens file with Read access
    FILE *file = fopen("payments.dat", "rb");

    // if the file is not there yet, nothing is paid
    if (file == NULL)
    {
        return 0;
    }

    Payment p;
    double amount = 0;

    while (fread(&p, sizeof(Payment), 1, file) == 1)
    {
        if (p.participantID == participantID)
        {
            amount = p.paidAmount;
            break;
        }
    }

    fclose(file);

    return amount;
}

// Adds the amount to the attendee's payment record, makes a new record if there is none
void save_payment(int participantID, int eventID, double amount)
{
    // Opens file with Read access
    FILE *file = fopen("payments.dat", "rb");

    // using the temp file method
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        if (file != NULL)
        {
            fclose(file);
        }
        return;
    }

    Payment p;
    int found = 0;

    // if the file is not there yet, there is nothing to copy
    if (file != NULL)
    {
        while (fread(&p, sizeof(Payment), 1, file) == 1)
        {
            if (p.participantID == participantID)
            {
                found = 1;
                p.paidAmount += amount;
            }

            fwrite(&p, sizeof(Payment), 1, temp);
        }

        fclose(file);
    }

    // no record before, so a new one is added
    if (!found)
    {
        p.participantID = participantID;
        p.eventID = eventID;
        p.paidAmount = amount;
        fwrite(&p, sizeof(Payment), 1, temp);
    }

    fclose(temp);

    // deletes payments.dat(old) and renames temp.dat to payments.dat (new)
    remove("payments.dat");
    rename("temp.dat", "payments.dat");
}

// Deletes the payment record of an attendee (used when registration is cancelled)
void remove_payment(int participantID)
{
    FILE *file = fopen("payments.dat", "rb");

    // no file, nothing to remove
    if (file == NULL)
    {
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(file);
        return;
    }

    Payment p;

    // copies every record except the target
    while (fread(&p, sizeof(Payment), 1, file) == 1)
    {
        if (p.participantID != participantID)
        {
            fwrite(&p, sizeof(Payment), 1, temp);
        }
    }

    fclose(file);
    fclose(temp);

    remove("payments.dat");
    rename("temp.dat", "payments.dat");
}

// Takes a payment, gives the seat when the fee is fully paid
void make_payment(void)
{
    // Opens file with Read access
    FILE *attFile = fopen("attendees.dat", "rb");

    // Checks if the file is there
    if (attFile == NULL)
    {
        printf("\nNo attendees found, first register an attendee. ");
        return;
    }

    int targetID;
    int found = 0;
    Attendee a;

    printf("\nEnter Participant ID to pay for: ");
    scanf("%d", &targetID);

    // checks if the attendee is real or not (existence)
    while (fread(&a, sizeof(Attendee), 1, attFile) == 1)
    {
        if (a.participantID == targetID)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nParticipant ID %d not found\n", targetID);
        fclose(attFile);
        return;
    }

    if (a.paid)
    {
        printf("\n%s has already paid fully.\n", a.name);
        fclose(attFile);
        return;
    }

    // finding the event of the attendee for the fee and seat check
    FILE *eventFile = fopen("events.dat", "rb");
    if (eventFile == NULL)
    {
        printf("\nNo events found. ");
        fclose(attFile);
        return;
    }

    Event e;
    found = 0;

    while (fread(&e, sizeof(Event), 1, eventFile) == 1)
    {
        if (e.id == a.eventID)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Event ID %d not found\n", a.eventID);
        fclose(eventFile);
        fclose(attFile);
        return;
    }

    // if event is full
    if (e.remainingSeats <= 0)
    {
        printf("This event is full, sorry!\n");
        fclose(eventFile);
        fclose(attFile);
        return;
    }

    double alreadyPaid = paid_amount(targetID);
    double due = e.registrationFee - alreadyPaid;
    double amount;

    printf("\nEvent: %s\n", e.title);
    printf("Registration Fee: ৳%.2f\n", e.registrationFee);
    printf("Already Paid: ৳%.2f\n", alreadyPaid);
    printf("Due: ৳%.2f\n", due);

    printf("Enter Amount to pay: \n");
    scanf("%lf", &amount);

    // amount must be positive and cannot be more than the due
    if (amount <= 0 || amount > due)
    {
        printf("Invalid amount. \n");
        fclose(eventFile);
        fclose(attFile);
        return;
    }

    // saves the payment to payments.dat
    save_payment(targetID, a.eventID, amount);

    // still has due, so no seat yet
    if (amount < due)
    {
        printf("Payment received! Remaining due: ৳%.2f\n", due - amount);
        fclose(eventFile);
        fclose(attFile);
        return;
    }

    // fully paid, marks the attendee as paid
    // using the temp file method here again
    rewind(attFile);

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(eventFile);
        fclose(attFile);
        return;
    }

    Attendee tempAttendee;
    while (fread(&tempAttendee, sizeof(Attendee), 1, attFile) == 1)
    {
        if (tempAttendee.participantID == targetID)
        {
            tempAttendee.paid = 1;
        }

        fwrite(&tempAttendee, sizeof(Attendee), 1, temp);
    }

    fclose(attFile);
    fclose(temp);

    // deletes attendees.dat(old) and renames temp.dat to attendees.dat (new)
    remove("attendees.dat");
    rename("temp.dat", "attendees.dat");

    // gives the seat
    rewind(eventFile);

    temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(eventFile);
        return;
    }

    Event tempEvent;
    while (fread(&tempEvent, sizeof(Event), 1, eventFile) == 1)
    {
        if (tempEvent.id == a.eventID)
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

    printf("Payment complete! Seat reserved for %s.\n", a.name);
}

// Shows the payment status of one attendee
void check_payment(void)
{
    // Opens file with Read access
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

    printf("\nEnter Participant ID to check: ");
    scanf("%d", &targetID);

    while (fread(&a, sizeof(Attendee), 1, file) == 1)
    {
        if (a.participantID == targetID)
        {
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
    {
        printf("\nParticipant ID %d not found\n", targetID);
        return;
    }

    // finding the event of the attendee for the fee
    FILE *eventFile = fopen("events.dat", "rb");
    if (eventFile == NULL)
    {
        printf("\nNo events found. \n");
        return;
    }

    Event e;
    found = 0;

    while (fread(&e, sizeof(Event), 1, eventFile) == 1)
    {
        if (e.id == a.eventID)
        {
            found = 1;
            break;
        }
    }

    fclose(eventFile);

    if (!found)
    {
        printf("\nEvent ID %d not found\n", a.eventID);
        return;
    }

    double alreadyPaid = paid_amount(targetID);

    printf("\nParticipant ID: %d\n", a.participantID);
    printf("Name: %s\n", a.name);
    printf("Event: %s\n", e.title);
    printf("Status: %s\n", a.paid ? "Paid" : "Unpaid");
    printf("Registration Fee: ৳%.2f\n", e.registrationFee);
    printf("Paid So Far: ৳%.2f\n", alreadyPaid);
    printf("Due: ৳%.2f\n", e.registrationFee - alreadyPaid);
}

void payment_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("Payment Menu\n");
        printf("1. Make a Payment\n");
        printf("2. Check Payment Status\n");
        printf("0. Back\n");

        printf("Enter choice: \n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            make_payment();
            break;
        case 2:
            check_payment();
            break;
        default:
            break;
        }
    }
}
