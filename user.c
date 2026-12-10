#include <stdio.h>
#include <string.h>
#include "user.h"

char *roleNames[4] = 
{ "Super Admin", "Admin", "Manager", "Cashier" };


// 1 mane access ache use korar
int roleAccess[4][5] =
{
    {1, 1, 1, 1, 1}, //sAdmin
    {1, 1, 1, 1, 0}, //admin
    {1, 0, 1, 0, 0}, //manager
    {0, 1, 0, 1, 0} // cashier
};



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