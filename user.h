#ifndef USER_H
#define USER_H

#define SUPER_ADMIN 1
#define ADMIN 2
#define MANAGER 3
#define CASHIER 4

typedef struct
{
    int userID;
    char name[100];
    unsigned long passwordHash;
    int role;
} User;

// Functions:
int user_id_manager(void);


#endif