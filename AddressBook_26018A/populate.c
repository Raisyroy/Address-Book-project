 #include "populate.h"

Contact dummyContacts[] =
{
    {"John", "9876543210", "john@gmail.com"},
    {"Alice", "9876543211", "alice@gmail.com"},
    {"Bob", "9876543212", "bob@gmail.com"},
    {"Carol", "9876543213", "carol@gmail.com"},
    {"David", "9876543214", "david@gmail.com"}
};


void populateAddressBook(AddressBook *addressBook)
{
    int i;

    for (i = 0; i < 5; i++)
    {
        addressBook->contacts[addressBook->contactCount]
            = dummyContacts[i];

        addressBook->contactCount++;
    }
}