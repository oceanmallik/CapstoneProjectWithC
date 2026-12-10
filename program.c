#include<stdio.h>
#include "event.h"
#include "attendee.h"
#include "employee.h"
#include "payment.h"
#include "user.h"

int main()
{
    int choice;
    do
    {
        printf("EVENT MANAGEMENT SYSTEM\n");
        printf("Type any number from the list to enter\n");
        printf("1. Event Management\n");
        printf("2. Attendee Management\n");
        printf("3. Employee Management\n");
        printf("4. Payment Management\n");
        printf("0. Exit Program\n");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                // Event Management Function called from event.c
                event_menu();
                break;
            case 2:
                // Attendee Management Function called from attendee.c
                attendee_menu();
                break;
            case 3:
                // Employee Management Function called from employee.c
                employee_menu();
                break;
            case 4:
                // Payment Management Function called from payment.c
                payment_menu();
                break;
            case 0:
                printf("Exiting Program. adiós!\n");
                break;
            default:
                printf("Invalid option, Sorry! Please choose 1 or 0. \n");
        }
    }
    while (choice != 0);

    return 0;
}
