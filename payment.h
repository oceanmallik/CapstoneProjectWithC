#ifndef PAYMENT_H
#define PAYMENT_H

typedef struct
{
    int participantID;
    int eventID;
    double paidAmount;
} Payment;

// Functions:
void payment_menu(void);
void make_payment(void);
void check_payment(void);
double paid_amount(int participantID);
void save_payment(int participantID, int eventID, double amount);
void remove_payment(int participantID);

#endif
