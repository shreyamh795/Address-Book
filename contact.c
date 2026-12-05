#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include<ctype.h>

int validateName(char *name)
{
    int i;

    if (strlen(name) == 0)
        return 0;

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]) && name[i] != ' ')
        {
            printf("Invalid name! Use only alphabets.\n");
            return 0;
        }
    }

    return 1;
}


int validatePhone(AddressBook *addressBook, char *phone)
{
    int i;

    /* Check length */
    if (strlen(phone) != 10)
    {
        printf("Invalid phone number! Enter exactly 10 digits.\n");
        return 0;
    }

    /* Check first digit */
    if (phone[0] != '6' && phone[0] != '7' &&
        phone[0] != '8' && phone[0] != '9')
    {
        printf("Invalid phone number! It must start with 6, 7, 8, or 9.\n");
        return 0;
    }

    /* Check all characters are digits */
    for (i = 0; phone[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)phone[i]))
        {
            printf("Invalid phone number! Use only digits.\n");
            return 0;
        }
    }

    /* Check duplicate */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            printf("Phone number already exists!\n");
            return 0;
        }
    }

    return 1;
}


int validateEmail(AddressBook *addressBook, char *email)
{
    int i;
    int at = -1;
    int dot = -1;

    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i] == '@')
            at = i;

        if (email[i] == '.')
            dot = i;
    }

    if (at <= 0 || dot <= at + 1 || email[dot + 1] == '\0')
    {
        printf("Invalid email format!\n");
        return 0;
    }

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            printf("Email already exists!\n");
            return 0;
        }
    }

    return 1;
}

void listContacts(AddressBook *addressBook, int sortCriteria) 

{
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                
    if (sortChoice == 4)
        return;

    // Sorting
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            int result = 0;

            if (sortChoice == 1)
            {
                result = strcmp(addressBook->contacts[i].name,
                                 addressBook->contacts[j].name);
            }
            else if (sortChoice == 2)
            {
                result = strcmp(addressBook->contacts[i].phone,
                                 addressBook->contacts[j].phone);
            }
            else if (sortChoice == 3)
            {
                result = strcmp(addressBook->contacts[i].email,
                                 addressBook->contacts[j].email);
            }
            else
            {
                printf("Invalid sorting choice!\n");
                return;
            }

            if (result > 0)
            {
                Contact temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    printf("\n=========Contacts List=========\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("================================\n");
        printf("Name:   %s\nPhone:  %s\nEmail:  %s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
         printf("================================\n");       
    }
}


void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    int attempts;
    int phoneAttempts;
    int emailAttempts;

    if (addressBook->contactCount == MAX_CONTACTS)
    {
        printf("Address Book is full\n");
        return;
    }

    /*ENTER NAME OF THE CONTACT*/
    attempts = 0;

    while (attempts < 3)
    {
        printf("Enter name: ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);

        if (validateName(addressBook->contacts[addressBook->contactCount].name))
        {
            break;
        }

        attempts++;
        printf("Attempts left: %d\n", 3 - attempts);
    }

    if (attempts == 3)
    {
        printf("Maximum attempts reached. Contact creation cancelled.\n");
        return;
    }


    /*ENTER PHONE NUMBER OF THE CONTACT*/
    phoneAttempts = 0;

    while (phoneAttempts < 3)
    {
        printf("Enter phone number: ");

        scanf("%19s",addressBook->contacts[addressBook->contactCount].phone);

        if (validatePhone(addressBook,addressBook->contacts[addressBook->contactCount].phone))
        {
            break;
        }

        phoneAttempts++;
        printf("Attempts left: %d\n", 3 - phoneAttempts);
    }

    if (phoneAttempts == 3)
    {
        printf("Maximum attempts reached. Contact creation cancelled.\n");
        return;
    }


    /*ENTER EMAIL OF THE CONTACT*/
    emailAttempts = 0;

    while (emailAttempts < 3)
    {
        printf("Enter email: ");

        scanf("%49s",addressBook->contacts[addressBook->contactCount].email);

        if (validateEmail(addressBook,addressBook->contacts[addressBook->contactCount].email))
        {
            break;
        }

        emailAttempts++;
        printf("Attempts left: %d\n", 3 - emailAttempts);
    }

    if (emailAttempts == 3)
    {
        printf("Maximum attempts reached. Contact creation cancelled.\n");
        return;
    }


    /* Increase count only after everything is valid */
    addressBook->contactCount++;

    printf("Contact no%d added successfully.\n",addressBook->contactCount);
    


}

int searchContact(AddressBook *addressBook) 
{
    int search_choice;
    printf("Select search criteria:\n");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("4. Exit\n");

    printf("Enter your choice for searching: ");
    scanf("%d", &search_choice);

    char name[50], phone[20], email[50];
    int found = 0; // flag to track matches

    switch (search_choice) {
        case 1:
            printf("Enter the search name: ");
            scanf(" %[^\n]", name);

            // First priority: prefix matches
            for (size_t i = 0; i < addressBook->contactCount; i++) {
                if (strncasecmp(addressBook->contacts[i].name, name, strlen(name)) == 0) {
                    printf("================================\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    printf("================================\n");
                    found = 1;
                }
            }

            // Second priority: substring matches
            for (size_t i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].name, name) != NULL &&
                    strncasecmp(addressBook->contacts[i].name, name, strlen(name)) != 0) {
                    printf("================================\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    printf("================================\n");
                    found = 1;
                }
            }

            return found ? 0 : -2;

        case 2:
            printf("Enter the search phone no: ");
            scanf(" %[^\n]", phone);
            for (size_t i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].phone, phone) != NULL) {
                    printf("================================\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    printf("================================\n");
                    found = 1;
                }
            }
            return found ? 0 : -2;

        case 3:
            printf("Enter the search Email id: ");
            scanf(" %[^\n]", email);
            for (size_t i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].email, email) != NULL) {
                    printf("================================\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n",
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    printf("================================\n");
                    found = 1;
                }
            }
            return found ? 0 : -2;

        case 4:
            return -1;
    }
    return -2;
}

void editContact(AddressBook *addressBook)
{
    int edit_choice;
    int search_choice;
    char search[50];
    char temp[50];
    int found[100];
    int count = 0;
    int index;
    int selected;

    printf("Select edit criteria:\n");
    printf("1. Edit name\n");
    printf("2. Edit phone\n");
    printf("3. Edit email\n");
    printf("Enter your choice for Editing: ");
    scanf("%d", &edit_choice);

    if (edit_choice < 1 || edit_choice > 3)
    {
        printf("Invalid choice!\n");
        return;
    }

    printf("Select search criteria:\n");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("4. Exit\n");
    printf("Enter your choice for searching: ");
    scanf("%d", &search_choice);

    if (search_choice == 4)
    {
        return;
    }

    if (search_choice < 1 || search_choice > 3)
    {
        printf("Invalid choice!\n");
        return;
    }

    if (search_choice == 1)
        printf("Enter the search name: ");
    else if (search_choice == 2)
        printf("Enter the search phone: ");
    else
        printf("Enter the search email: ");

    scanf(" %[^\n]", search);

    /*
     * Find matching contacts
     */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;

        if (search_choice == 1)
        {
            /*
             * Partial name search
             */
            if (strcasestr(addressBook->contacts[i].name, search) != NULL)
            {
                match = 1;
            }
        }
        else if (search_choice == 2)
        {
            /*
             * Exact phone search
             */
            if (strcmp(addressBook->contacts[i].phone, search) == 0)
            {
                match = 1;
            }
        }
        else if (search_choice == 3)
        {
            /*
             * Exact email search
             */
            if (strcasecmp(addressBook->contacts[i].email, search) == 0)
            {
                match = 1;
            }
        }

        if (match)
        {
            found[count] = i;
            count++;
        }
    }

    /*
     * No contact found
     */
    if (count == 0)
    {
        printf("Contact not found\n");
        return;
    }

    /*
     * Display matching contacts
     */
    for (int i = 0; i < count; i++)
    {
        index = found[i];

        printf("================================\n");
        printf("Name: %s\n", addressBook->contacts[index].name);
        printf("Phone: %s\n", addressBook->contacts[index].phone);
        printf("Email: %s\n", addressBook->contacts[index].email);
        printf("================================\n");
    }

    /*
     * If multiple contacts are found
     */
    if (count > 1)
    {
        printf("Multiple contacts found.\n");
        printf("Enter the contact number to edit: ");
        scanf("%d", &selected);

        if (selected < 1 || selected > count)
        {
            printf("Invalid selection!\n");
            return;
        }

        index = found[selected - 1];
    }
    else
    {
        index = found[0];
    }

    /*
     * ================= EDIT NAME =================
     */
    if (edit_choice == 1)
    {
        printf("Enter the new name: ");
        scanf(" %[^\n]", temp);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index &&
                strcasecmp(addressBook->contacts[i].name, temp) == 0)
            {
                printf("Can't be the same for more than one contact!\n");
                return;
            }
        }

        strcpy(addressBook->contacts[index].name, temp);

        printf("Name updated successfully!\n");
    }

    /*
     * ================= EDIT PHONE =================
     */
    else if (edit_choice == 2)
    {
        printf("Enter the new phone no: ");
        scanf(" %[^\n]", temp);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index &&
                strcmp(addressBook->contacts[i].phone, temp) == 0)
            {
                printf("Can't be the same for more than one contact!\n");
                return;
            }
        }

        strcpy(addressBook->contacts[index].phone, temp);

        printf("Phone updated successfully!\n");
    }

    /*
     * ================= EDIT EMAIL =================
     */
    else if (edit_choice == 3)
    {
        printf("Enter the new email: ");
        scanf(" %[^\n]", temp);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index &&
                strcasecmp(addressBook->contacts[i].email, temp) == 0)
            {
                printf("Can't be the same for more than one contact!\n");
                return;
            }
        }

        strcpy(addressBook->contacts[index].email, temp);

        printf("Email updated successfully!\n");
    }
}



void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int index = searchContact(addressBook);
        if(index==-1)
        printf("Exit from search contact\n");
    else if(index==-2)
    printf("Contact not found\n");
else
{
    for(int i=index;i<addressBook->contactCount;i++)
    addressBook->contacts[i]=addressBook->contacts[i+1];
    addressBook->contactCount--;
}
   
}