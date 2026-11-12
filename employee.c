#include <stdio.h>
#include "employee.h"
#include "event.h"

// Simply prints the employees
void show_employees(void)
{
    // Opens file with Read access
    FILE *file = fopen("employees.dat", "rb");

    // Checks if file is empty or not
    if (file == NULL)
    {
        printf("\nNo Employees here. \n");
        return;
    }

    Employee emp;

    printf("\nList of All Employees\n");

    // reads one employee at a time until the end of the file
    while (fread(&emp, sizeof(Employee), 1, file) == 1)
    {
        printf("\nEmployee ID: %d\n", emp.employeeID);
        printf("Event ID: %d\n", emp.eventID);
        printf("Name: %s\n", emp.name);
        printf("Email: %s\n", emp.email);
        printf("Phone: %s\n", emp.phone);
        printf("Role: %s\n", emp.role);
        printf("Salary: ৳%.2f\n", emp.salary);
    }

    fclose(file);
}

// Generate next employee ID
int employee_id_manager(void)
{
    // Opens the file with read access
    FILE *file = fopen("employees.dat", "rb");

    // if the file is not there yet, the first ID is 1
    if (file == NULL)
    {
        return 1;
    }

    int maxID = 0;
    Employee emp;

    // remembers the highest id
    while (fread(&emp, sizeof(Employee), 1, file) == 1)
    {
        if (emp.employeeID > maxID)
        {
            maxID = emp.employeeID;
        }
    }

    fclose(file);

    // returns next id after the highest
    return maxID + 1;
}

// Registers an employee to an event
void register_employee(void)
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

    printf("\nEnter Event ID to assign the employee to: ");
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

    // if the event has no staff slots left
    if (e.remainingStaff <= 0)
    {
        printf("\nThis event already has its full staff, sorry!\n");
        fclose(eventFile);
        return;
    }

    // Opens file with binary access
    FILE *file = fopen("employees.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");
        fclose(eventFile);
        return;
    }

    Employee emp;
    // Assigns the next ID
    emp.employeeID = employee_id_manager();
    emp.eventID = targetID;

    printf("\nEmployee ID: %d\n", emp.employeeID);
    printf("Event: %s\n", e.title);

    printf("Enter Name: \n");
    scanf(" %[^\n]", emp.name);

    printf("Enter Email: \n");
    scanf(" %[^\n]", emp.email);

    printf("Enter Phone: \n");
    scanf(" %[^\n]", emp.phone);

    printf("Enter Role: \n");
    scanf(" %[^\n]", emp.role);

    printf("Enter Salary: \n");
    scanf("%lf", &emp.salary);

    // salary cannot be negative
    if (emp.salary < 0)
    {
        printf("Invalid salary. \n");
        fclose(file);
        fclose(eventFile);
        return;
    }

    // Write the info to file
    fwrite(&emp, sizeof(Employee), 1, file);
    fclose(file);

    // Rewinds file to read from start
    rewind(eventFile);

    // using the temp file method to take one staff slot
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
            tempEvent.remainingStaff--;
        }

        fwrite(&tempEvent, sizeof(Event), 1, temp);
    }

    fclose(eventFile);
    fclose(temp);

    // deletes events.dat(old) and renames temp.dat to events.dat (new)
    remove("events.dat");
    rename("temp.dat", "events.dat");

    printf("Employee Registered! \n");
}

void employee_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("\nEmployee Menu\n");
        printf("1. Register an Employee\n");
        printf("2. Show all Employee\n");
        printf("0. Back\n");

        printf("Enter coice: \n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            register_employee();
            break;
        case 2:
            show_employees();
            break;
        default:
            break;
        }
    }
}