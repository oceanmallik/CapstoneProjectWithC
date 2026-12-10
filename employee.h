#ifndef EMPLOYEE_H
#define EMPLOYEE_H

typedef struct
{
    int employeeID;
    char name[100];
    char email[100];
    char phone[20];
    char role[50];
    double salary;
} Employee;

typedef struct
{
    int employeeID;
    int eventID;
} Assignment;


// Functions: 
void employee_menu(void);
void register_employee(void);
void show_employees(void);
void assign_employee(void);
void update_employee(void);

#endif