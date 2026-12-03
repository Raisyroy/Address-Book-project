 #include <stdio.h>

#include "contact.h"
#include "file.h"


int main()
{
    AddressBook addressBook;

    int choice;
    int sortChoice;


    // Initialize 

    initialize(&addressBook);


    // Menu 

    do
    {
        printf("\n");
        printf("====================================\n");
        printf("          ADDRESS BOOK              \n");
        printf("====================================\n");

        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");


        printf("\nEnter your choice: ");
        scanf("%d", &choice);


        switch (choice)
        {
            case 1:

                createContact(&addressBook);

                break;


            case 2:

                searchContact(&addressBook);

                break;


            case 3:

                editContact(&addressBook);

                break;


            case 4:

                deleteContact(&addressBook);

                break;


            case 5:

                printf("\nSort contacts by:\n");

                printf("1. Name\n");
                printf("2. Phone\n");
                printf("3. Email\n");

                printf("Enter choice: ");

                scanf("%d", &sortChoice);


                if (sortChoice < 1 ||
                    sortChoice > 3)
                {
                    printf("Invalid sorting choice.\n");
                }
                else
                {
                    listContacts(&addressBook,
                                 sortChoice);
                }

                break;


            case 6:

                saveContactsToFile(&addressBook);

                break;


            case 7:

                saveContactsToFile(&addressBook);

                printf("Thank you!\n");
                printf("Exiting Address Book...\n");

                break;


            default:

                printf("Invalid choice.\n");
        }

    } while (choice != 7);


    return 0;
}