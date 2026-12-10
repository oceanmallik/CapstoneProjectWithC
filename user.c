#include <stdio.h>
#include <string.h>
#include "user.h"

char *roleNames[4] =
    {"Super Admin", "Admin", "Manager", "Cashier"};

// 1 mane access ache use korar
int roleAccess[4][5] = {
        {1, 1, 1, 1, 1}, // sAdmin
        {1, 1, 1, 1, 0}, // admin
        {1, 0, 1, 0, 0}, // manager
        {0, 1, 0, 1, 0}  // cashier
};

// turns password into a number, so real password is not readable
unsigned long hash_password(char password[])
{
    unsigned long hash = 5381;
    int i = 0;

    while (password[i] != '\0')
    {
        hash = hash * 33 + password[i];
        i++;
    }

    return hash;
}

int user_id_manager(void)
{
    FILE *file = fopen("users.dat", "rb");

    if (file == NULL)
    {
        return 1;
    }

    int maxID = 0;
    User u;

    while (fread(&u, sizeof(User), 1, file) == 1)
    {
        if (u.userID > maxID)
        {
            maxID = u.userID;
        }
    }

    fclose(file);

    return maxID + 1;
}

// returns role name instead of returning an id of it
char *role_name(int role)
{
    if (role < SUPER_ADMIN || role > CASHIER)
    {
        return "Unknown";
    }

    return roleNames[role - 1];
}

// Checks if the role can open the menu
// menu: 1 Event, 2 Attendee, 3 Employee, 4 Payment, 5 User
int has_access(int role, int menu)
{
    // wrong role or wrong menu gets no access
    if (role < SUPER_ADMIN || role > CASHIER || menu < 1 || menu > 5)
    {
        return 0;
    }

    return roleAccess[role - 1][menu - 1];
}

// asking for a role, prints
int ask_role(void)
{
    int role;
    printf("Enter role: \n");
    printf("1. Super Admin\n");
    printf("2. Admin\n");
    printf("3. Manager\n");
    printf("4. Cashier\n");
    scanf("%d", &role);

    if (role < SUPER_ADMIN || role > CASHIER)
    {
        printf("Invalid role.\n");
        return 0;
    }

    return role;
}

// super admin adds users
void add_user(int role)
{
    // Opens file with append binary access
    FILE *file = fopen("users.dat", "ab");
    if (file == NULL)
    {
        printf("Error: Cannot open file. \n");
        return;
    }

    User u;
    char password[50];

    // Assigns the next ID
    u.userID = user_id_manager();
    u.role = role;

    printf("\nUser ID: %d\n", u.userID);

    printf("Enter Name: \n");
    scanf(" %[^\n]", u.name);

    printf("Enter Password: \n");
    scanf(" %[^\n]", password);
    u.passwordHash = hash_password(password);

    // Writes the new entry to the file
    fwrite(&u, sizeof(User), 1, file);
    fclose(file);

    printf("User Created! \n");
}

// Simply prints the users (passwords are never shown)
void show_users(void)
{
    // Opens file with Read access
    FILE *file = fopen("users.dat", "rb");

    // Checks if file is empty or not
    if (file == NULL)
    {
        printf("\nNo Users here. \n");
        return;
    }

    User u;

    printf("\nList of All Users\n");

    // reads one user at a time until the end of the file
    while (fread(&u, sizeof(User), 1, file) == 1)
    {
        printf("\nUser ID: %d\n", u.userID);
        printf("Name: %s\n", u.name);
        printf("Role: %s\n", role_name(u.role));
    }

    fclose(file);
}

// Existing user updater
void update_user(void)
{
    // Opens file with Read access
    FILE *file = fopen("users.dat", "rb");

    // checks if file empty
    if (file == NULL)
    {
        printf("\nNo users found to update\n");
        return;
    }

    int targetID;
    int choice;
    char newText[100];
    unsigned long newHash = 0;
    int newRole = 0;

    printf("\nEnter User ID to update: ");
    scanf("%d", &targetID);

    printf("\nWhat information to update? \n");
    printf("1. Name\n");
    printf("2. Password\n");
    printf("3. Role\n");
    printf("0. Back\n");

    printf("Enter Choice: \n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        printf("Enter new name: \n");
        scanf(" %[^\n]", newText);
        break;
    case 2:
        printf("Enter new password: \n");
        scanf(" %[^\n]", newText);
        newHash = hash_password(newText);
        break;
    case 3:
        // the first super admin always keeps the full access
        if (targetID == 1)
        {
            printf("The first super admin's role cannot be changed. \n");
            fclose(file);
            return;
        }

        newRole = ask_role();
        if (newRole == 0)
        {
            fclose(file);
            return;
        }
        break;
    case 0:
        fclose(file);
        return;
    default:
        printf("Invalid Input\n");
        fclose(file);
        return;
    }

    // using the temp file method
    // Opening file with Write access
    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(file);
        return;
    }

    int found = 0;
    User u;

    // Reads every record, copies, target gets the new info
    while (fread(&u, sizeof(User), 1, file) == 1)
    {
        if (u.userID == targetID)
        {
            found = 1;

            switch (choice)
            {
            case 1:
                strcpy(u.name, newText);
                break;
            case 2:
                u.passwordHash = newHash;
                break;
            case 3:
                u.role = newRole;
                break;
            }
        }

        // saves the records to temp file
        fwrite(&u, sizeof(User), 1, temp);
    }

    fclose(file);
    fclose(temp);

    // deletes old users.dat file and renames temp.dat to users.dat
    if (found)
    {
        remove("users.dat");
        rename("temp.dat", "users.dat");
        printf("User ID %d updated successfully!\n", targetID);
    }
    else
    {
        // this run if anything not found to change
        remove("temp.dat");
        printf("User ID %d not found. \n", targetID);
    }
}

void delete_user(void)
{
    // Opens the binary file with Read access
    FILE *file = fopen("users.dat", "rb");

    // If file empty
    if (file == NULL)
    {
        printf("\nNo users found to delete. ");
        return;
    }

    int targetID;

    printf("\nEnter User ID to delete: ");
    scanf("%d", &targetID);

    // the first super admin stays, so there is always someone who can login
    if (targetID == 1)
    {
        printf("The first super admin cannot be deleted. \n");
        fclose(file);
        return;
    }

    // We cannot edit the main file, so we make a temp file
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        printf("Error creating file. \n");
        fclose(file);
        return;
    }

    int found = 0;
    User u;

    // Reads every record 1 time, copies all except the target
    while (fread(&u, sizeof(User), 1, file) == 1)
    {
        if (u.userID == targetID)
        {
            // target id gets found
            found = 1;
        }
        else
        {
            // not gets found, continues to copy to temp file
            fwrite(&u, sizeof(User), 1, temp);
        }
    }

    fclose(file);
    fclose(temp);

    if (found)
    {
        // deletes users.dat(old) and renames temp.dat to users.dat (new)
        remove("users.dat");
        rename("temp.dat", "users.dat");
        printf("User ID %d deleted successfully!\n", targetID);
    }
    else
    {
        // Not deleted, so removes temp.dat
        remove("temp.dat");
        printf("User ID %d not found. \n", targetID);
    }
}

void user_menu(void)
{
    int choice = -1;
    int role;
    while (choice != 0)
    {
        printf("\nUser Menu\n");
        printf("1. Add a User\n");
        printf("2. Show all Users\n");
        printf("3. Delete a User\n");
        printf("4. Update a User\n");
        printf("0. Back\n");

        printf("Enter choice: \n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            role = ask_role();
            if (role != 0)
            {
                add_user(role);
            }
            break;
        case 2:
            show_users();
            break;
        case 3:
            delete_user();
            break;
        case 4:
            update_user();
            break;
        default:
            break;
        }
    }
}

// the login
int login(void)
{
    // Opens file with Read access
    FILE *file = fopen("users.dat", "rb");

    // first run, there are no users yet, so the first super admin gets created
    if (file == NULL)
    {
        printf("\nNo users found, create the first super admin account. \n");
        add_user(SUPER_ADMIN);
    }
    else
    {
        fclose(file);
    }

    int attempts = 0;
    int targetID;
    char password[50];
    User u;

    // 3 tries only
    while (attempts < 3)
    {
        printf("\nLOGIN\n");

        printf("Enter User ID: \n");
        scanf("%d", &targetID);

        printf("Enter Password: \n");
        scanf(" %[^\n]", password);

        file = fopen("users.dat", "rb");
        if (file == NULL)
        {
            printf("Error: Cannot open file. \n");
            return 0;
        }

        // reads one user at a time until a match or end of file
        while (fread(&u, sizeof(User), 1, file) == 1)
        {
            if (u.userID == targetID && u.passwordHash == hash_password(password))
            {
                fclose(file);
                printf("\nWelcome, %s!\n", u.name);
                return u.role;
            }
        }

        fclose(file);

        attempts++;
        printf("Wrong User ID or Password. \n");
    }

    return 0;
}