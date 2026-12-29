#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    printf("\n============================================================\n");
    printf("LIST CONTACTS\n");
    printf("============================================================\n");

    int choice;
    while(1)
    {
        // Display sorting preferences menu
        printf("\nChoose sorting preferences:\n");
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Return to Main Menu\n");

        printf("\n------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &sortCriteria);
        
        // Return to main menu if option 4 is selected
        if(sortCriteria == 4)
        {
            printf("\nReturning to Address Book Menu...\n");
            return;
        }

        // Check wether the entered sorting preference is valid
        if(sortCriteria != 1 && sortCriteria != 2 && sortCriteria != 3)
        {
            printf("\nYou entered and incorrect choice.\n");
            continue;
        }

        while(1)
        {
            // Display sorting order menu
            printf("\n------------------------------------------------------------\n");
            printf("\nChoose sorting order:\n");
            printf("1. Ascending\n");
            printf("2. Desending\n");
            printf("3. Returing to Sorting Preferences\n");

            printf("\n------------------------------------------------------------\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            // Return to sorting preference menu
            if(choice == 3)
            {
                printf("\nReturining to Sorting Prefrences...\n");
                break;
            }

            // Check wether the entered sorting order is valid 
            if(choice != 1 && choice != 2)
            {
                printf("\nYou entered and incorrect choice.\n");
                continue;
            }

            // Perform bubble sort based on the selected sorting prefrence and order
            for(int i = 0; i < addressBook->contactCount - 1; i++)
            {
                for(int j = 0; j < addressBook->contactCount - 1 - i; j++)
                {
                    int k = 0;
                    int comparision = 0;

                    // Compared contacts by name
                    if(sortCriteria == 1)
                    {
                        while((addressBook->contacts[j].name[k] != '\0' && addressBook->contacts[j + 1].name[k] != '\0' && addressBook->contacts[j].name[k] == addressBook->contacts[j + 1].name[k]))
                        {
                            k++;
                        }

                        comparision = addressBook->contacts[j].name[k] - addressBook->contacts[j + 1].name[k];
                    }

                    // Compare contacts by phone number
                    else if(sortCriteria == 2)
                    {
                        while((addressBook->contacts[j].phone[k] != '\0' && addressBook->contacts[j + 1].phone[k] != '\0' && addressBook->contacts[j].phone[k] == addressBook->contacts[j + 1].phone[k]))
                        {
                            k++;
                        }

                        comparision = addressBook->contacts[j].phone[k] - addressBook->contacts[j + 1].phone[k];
                    }

                    // Compare contacts by email id
                    else if (sortCriteria == 3)
                    {
                        while((addressBook->contacts[j].email[k] != '\0' && addressBook->contacts[j + 1].email[k] != '\0' && addressBook->contacts[j].email[k] == addressBook->contacts[j + 1].email[k]))
                        {
                            k++;
                        }

                        comparision = addressBook->contacts[j].email[k] - addressBook->contacts[j + 1].email[k];
                    }

                    // Checks sorting order and swap contacts 
                    if((choice == 1 && comparision > 0) || (choice == 2 && comparision < 0))
                    {
                        Contact temp;
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }

            // Display the sorted contact list 
            printf("\n------------------------------------------------------------\n");
            printf("%-20s %-15s %-30s\n", "Name", "Mobile", "Email");
            printf("------------------------------------------------------------\n");
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                printf("%-20s %-15s %-30s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            }

            //Displays after succesfully listing contacts
            printf("\n------------------------------------------------------------\n");
            printf("Contacts listed Succesfully!\n");
            printf("\nReturning to Address Book Menu...\n");
            return;
        }
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    printf("\n============================================================\n");
    printf("CREATE CONTACT\n");
    printf("============================================================\n");

    int isValid_phone;
    int isValid_email;

    Contact info;
    printf("\nEnter the contact informations:\n");  

    // Read the contact name
    printf("Name         : ");
    scanf(" %49[^\n]", info.name);

    while(1)
    {
        // Read the contact phone number
        printf("Phone Number : ");
        scanf(" %19[^\n]", info.phone);

        isValid_phone = validate_phone(addressBook, info.phone);

        // Check wether the entered phone number is valid or not
        if(isValid_phone == 0)
        {
            printf("\n\"The phone number you entered is invalid; please enter a valid one.\"\n");
            continue;
        }

        break;
    }

    while(1)
    {
        // Read the contact email id
        printf("Email        : ");
        scanf(" %49[^\n]", info.email);

        isValid_email = validate_email(addressBook, info.email);

        // Check wether the entered email address is valid or not
        if(isValid_email == 0)
        {
            printf("\n\"The email address you entered is invalid; please enter a valid one.\"\n");
            continue;
        }

        break;
    }

    // Copy the entered contact details info the Address Book
    strcpy(addressBook->contacts[addressBook->contactCount].name, info.name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, info.phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, info.email);

    // Increment the contact count after successfully adding the contact
    addressBook->contactCount++;

    printf("\n------------------------------------------------------------\n");
    printf("Your contact is created successfully.\n");
    printf("\nReturning to AddressBook Menu...\n");
        
    return;
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    printf("\n============================================================\n");
    printf("SEARCH CONTACT\n");
    printf("============================================================\n");

    int choice;
    while(1)
    {
        // Display search preferences menu
        printf("\nChoose search preference:\n");
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Return to Main Menu\n");

        printf("\n------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Returen to address book menu if selected option 4
        if(choice == 4)
        {
            printf("\nReturning to Address Book Menu...\n");
            break;
        }

        // Check wether the entered preference is valid
        if(choice != 1 && choice != 2 && choice != 3)
        {
            printf("\nYou entered and incorrect choice.\n");
            continue;
        }

        while (1)
        {
            // Variables declaration to store the input result
            char srch_name[50];
            char srch_phone[20];
            char srch_email[50];
            int flag = 0;

            // Read the input based on the selected preference 
            switch (choice)
            {
            case 1 :
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("Enter name: ");
                    scanf(" %49[^\n]", srch_name);
                }
                break;
            case 2 :
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("Enter phone number: ");
                    scanf("%s", srch_phone);
                }
                break;
            case 3 : 
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("Enter email: ");
                    scanf("%s", srch_email);
                }
                break;
            }

            // Search for matching contacts in Address Book
            printf("\n------------------------------------------------------------\n");

            for(int i = 0; i < addressBook->contactCount; i++)
            {
                char *result;

                // Search by name
                if(choice == 1)
                {
                    result = strcasestr(addressBook->contacts[i].name, srch_name);

                    if(result != NULL)
                    {
                        flag = 1;
                        printf("%d. %-20s %-15s %-28s\n", i, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    }
                }

                // Search by phone number
                else if(choice == 2)
                {
                    result = strcasestr(addressBook->contacts[i].phone, srch_phone);

                    if(result != NULL)
                    {
                        flag = 1;
                        printf("%d. %-20s %-15s %-28s\n", i, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    }
                }
                
                // Search by email
                else if(choice == 3)
                {
                    result = strcasestr(addressBook->contacts[i].email, srch_email);

                    if(result != NULL)
                    {
                        flag = 1;
                        printf("%d. %-20s %-15s %-28s\n", i, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    }
                }

            }

            // Display the search result found or not
            if(flag)
            {
                printf("\n------------------------------------------------------------\n");
                printf("Contect(s) listed succesfully.\n");
                printf("\nReturning to AddressBook Menu...\n");

                return 1;
            }
            else{
                printf("\n------------------------------------------------------------\n");
                printf("Contact not found.\n");
                printf("\nReturning to Address Book Menu...\n");
                return 0;
            }
        }
    }
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    printf("\n============================================================\n");
    printf("EDIT CONTACT\n");
    printf("============================================================\n");

    int result;
    int index;
    int choice;
    char new_name[50];
    char new_phone[20];
    char new_email[50];
    int isValid_phone;
    int isValid_email;

    // Checks, does the contact exist or not if exits edit the contact as per preference
    while(1)
    {
        // Check wether the contact exist or not 
        printf("\nSearch the contact you want to edit:\n");
        result = searchContact(addressBook);

        // If result is zero mean contact does not exist
        if(result == 0)
        {
            printf("\n------------------------------------------------------------\n");
            printf("Contact doesn't exist.\n");
            printf("Returning to Address Book Menu\n");
            return;
        }

        // If the contact exits ask for the indext of the contact you want to edit
        printf("\n------------------------------------------------------------\n");
        printf("\nEnter the index number of the contact you want to edit: ");
        scanf("%d", &index);

        // Display the menu of preference you want to edit (name, phone or email)
        printf("\n------------------------------------------------------------\n");
        printf("\nChoose the preference you want to edit:\n");
        printf("1. Name\n");
        printf("2. Phone Number\n");
        printf("3. Email\n");
        printf("4. Return to Main Menu\n");

        printf("\n------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Return to main menu if option 4 is selected
        if(choice == 4)
        {
            printf("\nReturning to AddressBook Menu...\n");
            return;
        }

        // Check wether the enter input is valid or not
        else if(choice != 1 && choice != 2 && choice != 3)
        {
            printf("\n------------------------------------------------------------\n");
            printf("Invalid choice. Please try again.\n");
            printf("------------------------------------------------------------\n");
            continue;
        }

        // Ask for the new info as per choice and add to database
        printf("\n------------------------------------------------------------\n");
        switch (choice)
        {

        // Edit the name
        case 1 :
            {
                // Read the new name
                printf("Enter new name: ");
                scanf(" %49[^\n]", new_name);

                // Update the new name in data base
                strcpy(addressBook->contacts[index].name, new_name);
            }
            break;
        
        // Edit the phone number
        case 2 :
            {
                while(1)
                {
                    //Read the new phone number
                    printf("Enter new phone number: ");
                    scanf(" %19[^\n]", new_phone);

                    isValid_phone = validate_phone(addressBook, new_phone);

                    // Check wether the entered phone number is valid or not
                    if(isValid_phone == 0)
                    {
                        printf("\n\"The phone number you entered is invalid; please enter a valid one.\"\n");
                        continue;
                    }

                    // Update the new phone number in data base if valid
                    strcpy(addressBook->contacts[index].phone, new_phone);

                    break;
                }   
            }
            break;
        
        // Edit the email id
        case 3 :
            {
                while(1)
                {
                    // Read the new email id
                    printf("Enter new email id: ");
                    scanf("%s", new_email);

                    isValid_email = validate_email(addressBook, new_email);

                    // Check wether the entered email address is valid or not 
                    if(isValid_email == 0)
                    {
                        printf("\n\"The email address you entered is invalid; please enter a valid one.\"\n");
                        continue;
                    }

                    // Update the new email id in data base if valid
                    strcpy(addressBook->contacts[index].email, new_email);

                    break;
                }
            }
        }

        // Display succes message once get edit
        printf("\n------------------------------------------------------------\n"); 
        printf("Contact edit succesfully.\n");
        printf("\nReturning to AddressBook Menu...\n");
        return;
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    printf("\n============================================================\n");
    printf("DELETE CONTACT\n");
    printf("============================================================\n");

    int result;
    int index;
    int confirmation;

    // Delete the contact from the data base if extist
    while(1)
    {
        printf("\nSearch the contact you want to delete:\n");
        result = searchContact(addressBook);

        // Check wether the contact exist or not
        if(result == 0)
        {
            printf("\n------------------------------------------------------------\n");
            printf("Contact not found.\n");
            printf("\nReturning to AddressBook Menu...\n");
            return;
        }

        // Ask for the index number from the listed list if exist, want to delete
        printf("\n------------------------------------------------------------\n");
        printf("\nEnter the index number of the contact you want to delete: ");
        scanf("%d", &index);

        // Confirmation 
        printf("\n------------------------------------------------------------\n");
        printf("\nAre you sure you want to delete Index %d contact?\n", index);
        printf("1. Yes\n");
        printf("2. No\n");

        printf("\n------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &confirmation);

        // As input option 2 is selection, returning to menu menu
        if(confirmation == 2)
        {
            printf("\n------------------------------------------------------------\n");
            printf("Returning to AddressBook Menu...\n");
            return;
        }

        for(int i = index; i < addressBook->contactCount; i++)
        {
            addressBook->contacts[index] = addressBook->contacts[index + 1];
        }
        addressBook->contactCount--;

        // Display success message once the contact is deleted.
        printf("\n------------------------------------------------------------\n");
        printf("Contact deleted succesfully.\n");
        printf("\nReturning to AddressBook Menu...\n");
        return;
    }
}

int validate_phone(AddressBook *addressBook, char *phone)
{
    /* Define the function for the phone number validation*/

    // Check wether the phone number contain exact 10 digits or not
    if(strlen(phone) != 10)
    {
        return 0;
    }

    // Check wether the phone number contain only digit in between 0 to 9 only
    for(int i = 0; i < 10; i++)
    {
        if((phone[i] >= '0') && (phone[i] <= '9'))
        {
            // Ture 
        }
        else
        {
            return 0;
        }
    }

    int result;

    // Check phone number is unique or not
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        result = strcmp(addressBook->contacts[i].phone, phone);

        if(result == 0)
        {
            return 0;
        }
    }

    return 1;
}

int validate_email(AddressBook *addressBook, char *email)
{
    /* Define the function for email id validation*/

    // Counters for the number of '@' and '.' characters
    int at_count = 0;
    int dot_count = 0;

    // Count the '@' characters in the email
    for(int i = 0; i < strlen(email); i++)
    {
        if(email[i] == '@')
        {
            at_count++;
        }
    }

    // Email must contain exactly one '@'
    if(at_count != 1)
    {
        return 0;
    }

    // Count the '.' characters in the email
    for(int i = 0; i < strlen(email); i++)
    {
        if(email[i] == '.')
        {
            dot_count++;
        }
    }

    // Email must contain exactly one '.'
    if(dot_count != 1)
    {
        return 0;
    }

    // Positions of '@' and '.' in the email
    int at_index = 0;
    int dot_index = 0;

    // Find the position of '@'
    while(email[at_index] != '@')
    {
        at_index++;
    }

    // Find the position of '.'
    while(email[dot_index] != '.')
    {
        dot_index++;
    }

    // '.' must come after '@' with at least one character in between
    if(dot_index - at_index <= 1)
    {
        return 0;
    }

    // Counters for characters before '@' and between '@' and '.'
    int bfr_at_char_count = 0;
    int afr_at_char_count = 0;

    // Count the characters before '@'
    while(email[bfr_at_char_count] != '@')
    {
        bfr_at_char_count++;
    }

    // Email must not start with '@' (username cannot be empty)
    if(bfr_at_char_count == 0)
    {
        return 0;
    }

    // Start checking from the character right after '@'
    int i = bfr_at_char_count + 1;

    // Count the characters between '@' and '.'
    while(email[i] != '.')
    {
        afr_at_char_count++;
        i++;
    }

    // Domain name between '@' and '.' cannot be empty
    if(afr_at_char_count == 0)
    {
        return 0;
    }

    // Only lowercase letters, digits, '@' and '.' are allowed
    if(email[dot_index + 1] == '\0')
    {
        return 0;
    }

    // Only lowercase letters, digits, '@' and '.' are allowed
    for(int i = 0; i < strlen(email); i++)
    {
        if(((email[i] >= 'a') && (email[i] <= 'z')) || ((email[i] >= '0') && (email[i] <= '9')) || (email[i] == '@') || (email[i] == '.'))
        {
            // Valid character, continue checking
        }
        else
        {
            // Invalid character found
            return 0;
        }
    }

    // Stores the result of string comparison
    int result;

    // Check that the email does not already exist in the address book
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        result = strcmp(addressBook->contacts[i].email, email);

        // Duplicate email found
        if(result == 0)
        {
            return 0;
        }
    }

    // All checks passed, email is valid
    return 1;
}