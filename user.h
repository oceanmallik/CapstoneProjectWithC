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
void user_menu(void);
void add_user(int role);
void show_users(void);
void delete_user(void);
void update_user(void);
int login(void);
int has_access(int role, int menu);
char *role_name(int role);

#endif