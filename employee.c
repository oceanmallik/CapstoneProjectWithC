#include <stdio.h>
#include "employee.h"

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

// Creates new entry of employees on employees.dat file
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

    // the width limits match the sizes in the Employee struct, so nothing overflows
    printf("Enter Name: \n");
    scanf(" %99[^\n]", emp.name);

    printf("Enter Email: \n");
    scanf(" %99[^\n]", emp.email);

    printf("Enter Phone: \n");
    scanf(" %19[^\n]", emp.phone);

    printf("Enter Role: \n");
    scanf(" %49[^\n]", emp.role);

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