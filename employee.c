#include <stdio.h>
#include "employee.h"

void employee_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("\nEmployee Menu\n");
        printf("1. Register an Employee\n");
        printf("0. Back\n");

        printf("Enter coice: \n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                register_employee();
                break;
            default:
                break;
        }
    }
}