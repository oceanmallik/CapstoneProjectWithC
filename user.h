#ifndef USER_H
#define USER_H

#define SUPER_ADMIN 1
#define ADMIN 2
#define manager 3
#define cashier 4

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