#ifndef ATTENDEE_H
#define ATTENDEE_H

typedef struct
{
    int participantID;
    char name[100];
    char email[100];
    char phone[20];
    int eventID;
} Attendee;

// Functions: 
void attendee_menu(void);
void register_attendee(void);
void search_attendee(void);


#endif