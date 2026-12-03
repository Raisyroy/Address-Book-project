 #include <stdio.h>
#include "file.h"

#define FILE_NAME "contacts.txt"


// Save contacts  

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");

    if (fp == NULL) 
    {
        printf("File cannot be opened.\n");
        return;
    }

    for (i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s\n",
                addressBook->contacts[i].name);

        fprintf(fp, "%s\n",
                addressBook->contacts[i].phone);

        fprintf(fp, "%s\n",
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully.\n");
}


// Load contacts  

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
    {
        return;
    }

    addressBook->contactCount = 0;

    while (addressBook->contactCount < MAX_CONTACTS)
    {
        // Read name 

        if (fscanf(fp, " %49[^\n]",
                   addressBook->contacts[addressBook->contactCount].name) != 1)
        {
            break;
        }


        // Read phone 

        if (fscanf(fp, " %19s",
                   addressBook->contacts[addressBook->contactCount].phone) != 1)
        {
            break;
        }


        // Read email  

        if (fscanf(fp, " %49s",
                   addressBook->contacts[addressBook->contactCount].email) != 1)
        {
            break;
        }


        addressBook->contactCount++;
    }

    fclose(fp);
} 