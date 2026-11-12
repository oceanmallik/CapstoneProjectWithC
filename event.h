#ifndef EVENT_H
#define EVENT_H

typedef struct
{
    int id;
    char title[100];
    char description[200];
    char dateTime[50];
    char venue[100];
    char room[100];
    int seatCapacity;
    int remainingSeats;
    int staffCapacity;
    int remainingStaff;
    double registrationFee;
} Event;

// Functions: 
void event_menu(void);
void create_event(void);
void show_events(void);
void delete_event(void);
void update_event(void);

#endif