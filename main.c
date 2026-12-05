/*
name         : shreya m H
student id     : 26018_230 
batch id       : 26012B
Description              : The following functions are implemented in the
                            Address Book project to manage contact list.

createContact()          : To create a new contact by entering name,
                            phone number and email ID.

searchContact()          : To search the saved contacts by name,
                            phone number or email ID.

editContact()            : To edit the name, phone number or email ID
                            of a saved contact.

deleteContact()          : To delete a saved contact from the
                            Address Book.

listContacts()           : To display all saved contacts and sort them
                            by name, phone number or email ID.

validateName()           : To validate the contact name and allow only
                            alphabets and spaces.

validatePhone()          : To validate the phone number and check
                            duplicate phone numbers.

validateEmail()          : To validate the email ID and check
                            duplicate email IDs.

initialize()             : To initialize the Address Book and load
                            saved contacts from the file.

saveContactsToFile()     : To save the contacts into a file.

loadContactsFromFile()   : To load the saved contacts from a file.

saveAndExit()            : To save the contacts and exit the program.

sample output  :
========== Address Book Menu ===========
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit
=========================================
Enter your choice: 1
Enter name: kartik
Enter phone number: 9008753444
Enter email: kartik@gmail.com
Contact no13 added successfully.
*/
#include <stdio.h>
#include "contact.h"

int main()
{
    int choice;
    AddressBook addressBook;
/*initialize address book and load existing contacts*/
    initialize(&addressBook);
/*displaying the main menu*/
    do
    {
        printf("\n========== Address Book Menu ==========\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save and Exit\n");
        printf("=======================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
/*performing operation according to user's choice*/
        switch (choice)
        {
            case 1:
                createContact(&addressBook);//creating new contact.
                break;

            case 2:
                searchContact(&addressBook);//serach for contact.
                break;

            case 3:
                editContact(&addressBook);//edit an existing contact.
                break;

            case 4:
                deleteContact(&addressBook);//delete an existing contact.
                break;

            case 5:
                listContacts(&addressBook, 0);//display contacts after.
                break;

            case 6:
                printf("\nSaving and Exiting...\n");//save contact and exist.
                saveContactsToFile(&addressBook);
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");//handle invalid menu choice.
        }

    } while (choice != 6);

    return 0;
}