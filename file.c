
#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    // Open the contacts file in write mode
    FILE *fptr = fopen("contacts.csv", "w");
    
    // Check whether the file was opened successfully
    if(fptr == NULL)
    {
        printf("COntacts File does not exist.\n");
        return;
    }

    // Write the total number of contacts as the first line
    fprintf(fptr, "%d\n", addressBook->contactCount); 

    // Write each contact's name, phone number, and email
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    // Close the contacts file
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    // Open the contacts file in read mode
    FILE *fptr = fopen("contacts.csv", "r");

    // Check whether the file was opened successfully
    if(fptr == NULL)
    {
        printf("FIle doesn't exist.\n");
        return;
    }
    
    // Read the total number of contacts from the first line
    fscanf(fptr, "%d\n", &addressBook->contactCount);

    // Read each contact's name, phone number, and email from the file
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    // Close the contacts file
    fclose(fptr);
}