#include <stdio.h>
#include "file.h"

// Saves all contacts into the CSV file
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen("contacts.csv", "w");

    if(fp == NULL)
    {
        printf("File cannot be opened\n");
        return;
    }

    fprintf(fp, "%d\n", addressBook->contactCount);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully!\n");
}

// Loads contacts from the CSV file into the address book
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen("contacts.csv", "r");

    if(fp == NULL)
    {
        return;
    }

    fscanf(fp, "%d\n", &addressBook->contactCount);

    if(addressBook->contactCount > MAX_CONTACTS)
    {
        addressBook->contactCount = MAX_CONTACTS;
    }

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fp, "%49[^,],%10[^,],%49[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    fclose(fp);
}