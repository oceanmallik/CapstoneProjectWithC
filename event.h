#ifndef EVENT_H
#define EVENT_H

typedef struct
{
    int id;
    char title[100];
    char description[200];
    char dataTime[50];
    char venue[100];
    char room[100];
    int seatCapacity;
    int remainingSeats;
    double registrationFee;
} Event;


void event_menu(void);

#endif