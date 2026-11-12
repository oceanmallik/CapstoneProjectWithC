#ifndef EMPLOYEE_H
#define EMPLOYEE_H

typedef struct
{
    int participantID;
    char name[100];
    char email[100];
    char phone[20];
    int eventID;
} Attendee;

// Functions: 
void employee_menu(void);


#endif