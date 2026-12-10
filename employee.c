#include <stdio.h>
#include <string.h>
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
    // Opens file with append binary access
    FILE *file = fopen("employees.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");
        return;
    }

    Employee emp;

    // Assigns the next ID
    emp.employeeID = employee_id_manager();

    printf("\nEmployee ID: %d\n", emp.employeeID);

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
        return;
    }

    // Writes the new entry to the file
    fwrite(&emp, sizeof(Employee), 1, file);
    fclose(file);

    printf("Employee Registered! \n");
}

// Assigns an existing employee to an event
void assign_employee(void)
{
    // checking the employee exists
    FILE *empFile = fopen("employees.dat", "rb");
    if (empFile == NULL)
    {
        printf("\nNo employees found, first register an employee. ");
        return;
    }

    int empID;
    int eventID;
    int found = 0;
    Employee emp;

    printf("\nEnter Employee ID to assign: ");
    scanf("%d", &empID);

    while (fread(&emp, sizeof(Employee), 1, empFile) == 1)
    {
        if (emp.employeeID == empID)
        {
            found = 1;
            break;
        }
    }
    fclose(empFile);

    if (!found)
    {
        printf("\nEmployee ID %d not found\n", empID);
        return;
    }

    // checking the event exists and has a free staff slot
    FILE *eventFile = fopen("events.dat", "rb+");
    if (eventFile == NULL)
    {
        printf("\nNo events found, first try creating an event. ");
        return;
    }

    Event e;
    found = 0;

    printf("Enter Event ID to assign %s to: ", emp.name);
    scanf("%d", &eventID);

    while (fread(&e, sizeof(Event), 1, eventFile) == 1)
    {
        if (e.id == eventID)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nEvent ID %d not found\n", eventID);
        fclose(eventFile);
        return;
    }

    if (e.remainingStaff <= 0)
    {
        printf("\nThis event already has its full staff, sorry!\n");
        fclose(eventFile);
        return;
    }

    // blocking duplicate assignment
    FILE *file = fopen("assignments.dat", "rb");
    if (file != NULL)
    {
        Assignment check;
        while (fread(&check, sizeof(Assignment), 1, file) == 1)
        {
            if (check.employeeID == empID && check.eventID == eventID)
            {
                printf("\n%s is already assigned to this event.\n", emp.name);
                fclose(file);
                fclose(eventFile);
                return;
            }
        }
        fclose(file);
    }

    // saving the assignment
    file = fopen("assignments.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");
        fclose(eventFile);
        return;
    }

    Assignment asg;
    asg.employeeID = empID;
    asg.eventID = eventID;
    fwrite(&asg, sizeof(Assignment), 1, file);
    fclose(file);

    // taking one staff slot
    rewind(eventFile); // moves indicator to beginning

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
        if (tempEvent.id == eventID)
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

    printf("%s assigned to %s!\n", emp.name, e.title);
}

// Existing employee updater
void update_employee(void)
{
    // Opens file with Read access
    FILE *file = fopen("employees.dat", "rb");

    // checks if file empty
    if (file == NULL)
    {
        printf("\nNo employees found to update\n");
        return;
    }

    int targetID;
    int choice;
    char newText[100];
    double newSalary = 0;

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &targetID);

    printf("\nWhat information to update? \n");
    printf("1. Name\n");
    printf("2. Email\n");
    printf("3. Phone\n");
    printf("4. Role\n");
    printf("5. Salary\n");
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
        printf("Enter new phone: \n");
        scanf(" %[^\n]", newText);
        break;
    case 4:
        printf("Enter new role: \n");
        scanf(" %[^\n]", newText);
        break;
    case 5:
        printf("Enter new salary: \n");
        scanf("%lf", &newSalary);

        // salary cannot be negative
        if (newSalary < 0)
        {
            printf("Invalid salary. \n");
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
    Employee emp;

    // Reads every record, copies, target gets the new info
    while (fread(&emp, sizeof(Employee), 1, file) == 1)
    {
        if (emp.employeeID == targetID)
        {
            found = 1;

            switch (choice)
            {
            case 1:
                strcpy(emp.name, newText);
                break;
            case 2:
                strcpy(emp.email, newText);
                break;
            case 3:
                strcpy(emp.phone, newText);
                break;
            case 4:
                strcpy(emp.role, newText);
                break;
            case 5:
                emp.salary = newSalary;
                break;
            }
        }

        // saves the records to temp file
        fwrite(&emp, sizeof(Employee), 1, temp);
    }

    fclose(file);
    fclose(temp);

    // deletes old employees.dat file and renames temp.dat to employees.dat
    if (found)
    {
        remove("employees.dat");
        rename("temp.dat", "employees.dat");
        printf("Employee ID %d updated successfully!\n", targetID);
    }
    else
    {
        // this run if anything not found to change
        remove("temp.dat");
        printf("Employee ID %d not found. \n", targetID);
    }
}

void employee_menu(void)
{
    int choice = -1;
    while (choice != 0)
    {
        printf("\nEmployee Menu\n");
        printf("1. Register an Employee\n");
        printf("2. Show all Employee\n");
        printf("3. Assign Employee to Event\n");
        printf("4. Update an Employee\n");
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
        case 3:
            assign_employee();
            break;
        case 4:
            update_employee();
            break;
        default:
            break;
        }
    }
}