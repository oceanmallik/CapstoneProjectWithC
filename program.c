#include<stdio.h>
#include "event.h"
#include "attendee.h"
#include "employee.h"
#include "payment.h"
#include "user.h"

int main()
{
    int choice;
    int i;

    // menu names, the menu number - 1 is the position
    char *menuNames[5] = {"Event Management", "Attendee Management", "Employee Management", "Payment Management", "User Management"};

    // login first, 0 means the login failed
    int role = login();

    if (role == 0)
    {
        printf("Login failed. Exiting Program.\n");
        return 0;
    }

    do
    {
        printf("EVENT MANAGEMENT SYSTEM\n");
        printf("Logged in as: %s\n", role_name(role));
        printf("Type any number from the list to enter\n");

        // only the menus allowed for the role are shown
        for (i = 1; i <= 5; i++)
        {
            if (has_access(role, i))
            {
                printf("%d. %s\n", i, menuNames[i - 1]);
            }
        }
        printf("0. Exit Program\n");

        scanf("%d", &choice);

        // exit is for everyone, other options need access
        if (choice != 0 && !has_access(role, choice))
        {
            printf("Invalid option or access denied, Sorry! \n");
            continue;
        }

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
            case 5:
                // User Management Function called from user.c
                user_menu();
                break;
            case 0:
                printf("Exiting Program. adiós!\n");
                break;
        }
    }
    while (choice != 0);

    return 0;
}