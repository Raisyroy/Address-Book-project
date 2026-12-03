 #include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "contact.h"
#include "file.h"
#include "populate.h"


 
  // VALIDATE NAME

int validName(char name[])
{
    int i;

    if (name[0] == '\0')
    {
        return 0;
    }

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha(name[i]) && name[i] != ' ')
        {
            return 0;
        }
    }

    return 1;
}

 
   //VALIDATE PHONE
   

int validPhone(char phone[])
{
    int i;

    if (strlen(phone) != 10)
    {
        return 0;
    }

    for (i = 0; phone[i] != '\0'; i++)
    {
        if (!isdigit(phone[i]))
        {
            return 0;
        }
    }

    return 1;
}

 
  // VALIDATE EMAIL
   
int validEmail(char email[])
{
    int i;
    int at = 0;
    int dot = 0;

    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
        {
            at = 1;
        }

        if (email[i] == '.')
        {
            dot = 1;
        }
    }

    if (at == 1 && dot == 1)
    {
        return 1;
    }

    return 0;
}

 
   //CHECK DUPLICATE PHONE
    

int duplicatePhone(AddressBook *addressBook, char phone[])
{
    int i;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone,
                   phone) == 0)
        {
            return 1;
        }
    }

    return 0;
}


 
  // CHECK DUPLICATE EMAIL
   

int duplicateEmail(AddressBook *addressBook, char email[])
{
    int i;

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email,
                   email) == 0)
        {
            return 1;
        }
    }

    return 0;
}

 
   //INITIALIZE
   

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);

    if (addressBook->contactCount == 0)
    {
        populateAddressBook(addressBook);
    }
}


 
  // CREATE CONTACT
   

void createContact(AddressBook *addressBook)
{
    int i;


    //Check address book full /

    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is full.\n");
        return;
    }


    // New contact position /

    i = addressBook->contactCount;


    /* ---------------- NAME ---------------- */

    do
    {
        printf("\nEnter name: ");

        scanf(" %49[^\n]",
              addressBook->contacts[i].name);


        if (!validName(addressBook->contacts[i].name))
        {
            printf("Invalid name. Use alphabets only.\n");
        }

    } while (!validName(addressBook->contacts[i].name));


    // PHONE/

    do
    {
        printf("Enter phone: ");

        scanf(" %19s",
              addressBook->contacts[i].phone);


        if (!validPhone(addressBook->contacts[i].phone))
        {
            printf("Invalid phone. Enter 10 digits.\n");
        }

        else if (duplicatePhone(
                     addressBook,
                     addressBook->contacts[i].phone))
        {
            printf("Phone number already exists.\n");
        }

    } while (!validPhone(addressBook->contacts[i].phone) ||
             duplicatePhone(
                 addressBook,
                 addressBook->contacts[i].phone));


     // EMAIL/

    do
    {
        printf("Enter email: ");

        scanf(" %49s",
              addressBook->contacts[i].email);


        if (!validEmail(addressBook->contacts[i].email))
        {
            printf("Invalid email.\n");
        }

        else if (duplicateEmail(
                     addressBook,
                     addressBook->contacts[i].email))
        {
            printf("Email already exists.\n");
        }

    } while (!validEmail(addressBook->contacts[i].email) ||
             duplicateEmail(
                 addressBook,
                 addressBook->contacts[i].email));


    // Increase contact count /

    addressBook->contactCount++;

    printf("Contact created successfully.\n");
}

 
  // SEARCH CONTACT
    

void searchContact(AddressBook *addressBook)
{
    int choice;
    int i;
    int found = 0;

    char search[50];


    printf("\n========== SEARCH CONTACT ==========\n");

    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");


    printf("Enter choice: ");
    scanf("%d", &choice);


    // Check choice 

    if (choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }


    // Read search value /

    printf("Enter search value: ");

    scanf(" %49[^\n]", search);


    /* Search */

    for (i = 0;
         i < addressBook->contactCount;
         i++)
    {
        // Search by name 

        if (choice == 1)
        {
            if (strcmp(search,
                       addressBook->contacts[i].name) == 0)
            {
                printf("\nContact Found!\n");

                printf("Name  : %s\n",
                       addressBook->contacts[i].name);

                printf("Phone : %s\n",
                       addressBook->contacts[i].phone);

                printf("Email : %s\n",
                       addressBook->contacts[i].email);

                found = 1;
            }
        }


        //Search by phone 

        else if (choice == 2)
        {
            if (strcmp(search,
                       addressBook->contacts[i].phone) == 0)
            {
                printf("\nContact Found!\n");

                printf("Name  : %s\n",
                       addressBook->contacts[i].name);

                printf("Phone : %s\n",
                       addressBook->contacts[i].phone);

                printf("Email : %s\n",
                       addressBook->contacts[i].email);

                found = 1;
            }
        }


        //Search by email 

        else if (choice == 3)
        {
            if (strcmp(search,
                       addressBook->contacts[i].email) == 0)
            {
                printf("\nContact Found!\n");

                printf("Name  : %s\n",
                       addressBook->contacts[i].name);

                printf("Phone : %s\n",
                       addressBook->contacts[i].phone);

                printf("Email : %s\n",
                       addressBook->contacts[i].email);

                found = 1;
            }
        }
    }


    if (found == 0)
    {
        printf("Contact not found.\n");
    }
}

 
  // EDIT CONTACT
   

void editContact(AddressBook *addressBook)
{
    int searchChoice;
    int editChoice;

    int i;
    int found = 0;

    char search[50];


    printf("\n========== EDIT CONTACT ==========\n");


    // Find contact 

    printf("1. Search by Name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");

    printf("Enter choice: ");
    scanf("%d", &searchChoice);


    if (searchChoice < 1 || searchChoice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }


    printf("Enter search value: ");

    scanf(" %49[^\n]", search);


    /* Search */

    for (i = 0;
         i < addressBook->contactCount;
         i++)
    {
        if ((searchChoice == 1 &&
             strcmp(search,
                    addressBook->contacts[i].name) == 0)

            ||

            (searchChoice == 2 &&
             strcmp(search,
                    addressBook->contacts[i].phone) == 0)

            ||

            (searchChoice == 3 &&
             strcmp(search,
                    addressBook->contacts[i].email) == 0))
        {
            found = 1;
            break;
        }
    }


    // Not found 

    if (found == 0)
    {
        printf("Contact not found.\n");
        return;
    }


    // Display found contact 

    printf("\nContact Found!\n");

    printf("Name  : %s\n",
           addressBook->contacts[i].name);

    printf("Phone : %s\n",
           addressBook->contacts[i].phone);

    printf("Email : %s\n",
           addressBook->contacts[i].email);


    // Choose field to edit 

    printf("\nWhat do you want to edit?\n");

    printf("1. Edit Name\n");
    printf("2. Edit Phone\n");
    printf("3. Edit Email\n");

    printf("Enter choice: ");
    scanf("%d", &editChoice);


    // EDIT NAME 

    if (editChoice == 1)
    {
        do
        {
            printf("Enter new name: ");

            scanf(" %49[^\n]",
                  addressBook->contacts[i].name);


            if (!validName(
                    addressBook->contacts[i].name))
            {
                printf("Invalid name.\n");
            }

        } while (!validName(
                     addressBook->contacts[i].name));
    }

 //EDIT PHONE  

    else if (editChoice == 2)
    {
        char newPhone[20];


        do
        {
            printf("Enter new phone: ");

            scanf(" %19s", newPhone);


            if (!validPhone(newPhone))
            {
                printf("Invalid phone. Enter 10 digits.\n");
            }

            else if (duplicatePhone(addressBook,
                                    newPhone) &&
                     strcmp(addressBook->contacts[i].phone,
                            newPhone) != 0)
            {
                printf("Phone number already exists.\n");
            }

        } while (!validPhone(newPhone) ||
                 (duplicatePhone(addressBook,
                                 newPhone) &&
                  strcmp(addressBook->contacts[i].phone,
                         newPhone) != 0));


        strcpy(addressBook->contacts[i].phone,
               newPhone);
    }


   //EDIT EMAIL  

    else if (editChoice == 3)
    {
        char newEmail[50];


        do
        {
            printf("Enter new email: ");

            scanf(" %49s", newEmail);


            if (!validEmail(newEmail))
            {
                printf("Invalid email.\n");
            }

            else if (duplicateEmail(addressBook,
                                    newEmail) &&
                     strcmp(addressBook->contacts[i].email,
                            newEmail) != 0)
            {
                printf("Email already exists.\n");
            }

        } while (!validEmail(newEmail) ||
                 (duplicateEmail(addressBook,
                                 newEmail) &&
                  strcmp(addressBook->contacts[i].email,
                         newEmail) != 0));


        strcpy(addressBook->contacts[i].email,
               newEmail);
    }


    else
    {
        printf("Invalid choice.\n");
        return;
    }


    printf("Contact updated successfully.\n");
}


 
  // DELETE CONTACT
   

void deleteContact(AddressBook *addressBook)
{
    int index;
    int i;


    printf("\n========== DELETE CONTACT ==========\n");

    printf("Enter contact number to delete: ");

    scanf("%d", &index);


    // Convert 1-based number to 0-based index 

    index--;


    /* Validate index */

    if (index < 0 ||
        index >= addressBook->contactCount)
    {
        printf("Invalid contact number.\n");
        return;
    }


    // Shift contacts 

    for (i = index;
         i < addressBook->contactCount - 1;
         i++)
    {
        addressBook->contacts[i] =
            addressBook->contacts[i + 1];
    }


    //Reduce count 

    addressBook->contactCount--;


    printf("Contact deleted successfully.\n");
}


 
 //  LIST CONTACTS
    

void listContacts(AddressBook *addressBook,
                  int sortCriteria)
{
    Contact temp;

    int i;
    int j;


    if (addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }


    
      // SORT BY NAME
       
    if (sortCriteria == 1)
    {
        for (i = 0;
             i < addressBook->contactCount - 1;
             i++)
        {
            for (j = i + 1;
                 j < addressBook->contactCount;
                 j++)
            {
                if (strcmp(addressBook->contacts[i].name,
                           addressBook->contacts[j].name) > 0)
                {
                    temp = addressBook->contacts[i];

                    addressBook->contacts[i] =
                        addressBook->contacts[j];

                    addressBook->contacts[j] = temp;
                }
            }
        }
    }


     
      // SORT BY PHONE
      

    else if (sortCriteria == 2)
    {
        for (i = 0;
             i < addressBook->contactCount - 1;
             i++)
        {
            for (j = i + 1;
                 j < addressBook->contactCount;
                 j++)
            {
                if (strcmp(addressBook->contacts[i].phone,
                           addressBook->contacts[j].phone) > 0)
                {
                    temp = addressBook->contacts[i];

                    addressBook->contacts[i] =
                        addressBook->contacts[j];

                    addressBook->contacts[j] = temp;
                }
            }
        }
    }


     
      // SORT BY EMAIL
       
    else if (sortCriteria == 3)
    {
        for (i = 0;
             i < addressBook->contactCount - 1;
             i++)
        {
            for (j = i + 1;
                 j < addressBook->contactCount;
                 j++)
            {
                if (strcmp(addressBook->contacts[i].email,
                           addressBook->contacts[j].email) > 0)
                {
                    temp = addressBook->contacts[i];

                    addressBook->contacts[i] =
                        addressBook->contacts[j];

                    addressBook->contacts[j] = temp;
                }
            }
        }
    }


    // Diplay contacts  

    printf("\n");

    printf("No.\tName\t\tPhone\t\tEmail\n");

    printf("-------------------------------------------------\n");


    for (i = 0;
         i < addressBook->contactCount;
         i++)
    {
        printf("%d\t%s\t\t%s\t%s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
}
 
 