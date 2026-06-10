#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

//=======VALIDATION FUNCTIONS======//

int validateName(const char *str);
int validateNumber(long long num, char *numStr);
int validateEmail(const char *str);

//=====LIST CONTACTS======//

void listContacts(AddressBook *addressBook) 
{
    //Here the contacts are listed 
     if (addressBook->contactCount == 0) {    // if contactcount is equal to 0 then it return no contacts to display
        printf("\nNo contacts to display.\n");
        return;
    }

    //bubble sort by name to list contacts
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = i + 1; j < addressBook->contactCount; j++) {
            if (strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name) > 0) {
                Contact temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }
     //display contact list
    printf("\n===== Contact List =====\n");
    for (int i = 0; i < addressBook->contactCount; i++) { //Run a loop from 0 to contactscount
        printf("%d. %s | %s | %s\n", 
               i + 1, 
               addressBook->contacts[i].name, 
               addressBook->contacts[i].phone, 
               addressBook->contacts[i].email);
    }
   

    
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//=========ADD NEW CONTACT==========//

void createContact(AddressBook *addressBook)
{
	 //create contact and validate
    Contact newContact;
    int valid;

    // ===== Input Name =====
    do {
        printf("\nEnter Name: ");
        scanf(" %[^\n]",newContact.name);
         valid = validateName(newContact.name);//validation
    } while (valid);


    // ===== Input Phone =====
    long long num;
    do {
        printf("Enter Phone (10 digits): ");
        scanf("%lld", &num);
         valid = validateNumber(num, newContact.phone);//Validation
    } while (valid);


    // ===== Input Email =====
    do {
        printf("Enter Email: ");
        scanf("%s", newContact.email);
        valid = validateEmail(newContact.email);//validation
    } while (valid);

    // ===== Store Contact =======//
    //store contacts from temporary variable to structure
    strcpy(addressBook->contacts[addressBook->contactCount].name, newContact.name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, newContact.phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, newContact.email);
    addressBook->contactCount++;

    printf("\n✅ Contact added successfully!\n");

    
}
// ------validations--------//
//--------validate name--------//
int validateName(const char *str)
{
    for (int i = 0; str[i]; i++) {
        if (!((str[i] >= 'A' && str[i] <= 'Z') ||
              (str[i] >= 'a' && str[i] <= 'z') ||
               str[i] == ' ')) {
            printf(" Name should only contain alphabets and spaces.\n");//Name should be a character
            return 1;
        }
    }
    return 0;
}
//----------validate phone number-----//
int validateNumber(long long num, char *numStr)
{
    if (num < 1000000000LL || num > 9999999999LL) {
        printf(" Number must be exactly 10 digits.\n");//phone number should be 10 digits only
        return 1;
    }
    sprintf(numStr, "%lld", num);  // Convert number to string
    return 0;
}
//----------validate email----//
int validateEmail(const char *str)
{
    int len = strlen(str);
    if (len < 7) {
        printf(" Email too short or invalid.\n");//email should be greater than 7 characters
        return 1;
    }

    // Must end with .com
    if (strcmp(&str[len - 4], ".com") != 0) {
        printf(" Email must end with '.com'.\n");
        return 1;
    }

    // Must contain one @ (not first or last)
    const char *at = strchr(str, '@');
    if (!at || at == str || at == str + len - 1) {
        printf(" Invalid position of '@'.\n");
        return 1;
    }

    // Only one @ allowed
    if (strchr(at + 1, '@')) {
        printf(" '@' appears more than once.\n");
        return 1;
    }

    // Validate before '@'
    for (int i = 0; i < at - str; i++) {
        if (!((str[i] >= 'a' && str[i] <= 'z') ||
              (str[i] >= '0' && str[i] <= '9') ||
              str[i] == '_')) {
            printf(" Invalid character before '@'.\n");
            return 1;
        }
    }

    return 0;
}


//----------To search contacts-----------//
void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
      if (addressBook->contactCount == 0) {
        printf("\nNo contacts to search.\n");
        return;
    }
     
    char keyword[100];
    printf("Enter name or phone to search: ");
    scanf(" %[^\n]", keyword);

    int found = 0;
    printf("\nSearch Results:\n");
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strstr(addressBook->contacts[i].name, keyword) || 
            strstr(addressBook->contacts[i].phone, keyword)) {
            printf("%d. %s | %s | %s\n", 
                   i + 1, 
                   addressBook->contacts[i].name, 
                   addressBook->contacts[i].phone, 
                   addressBook->contacts[i].email);
            found = 1;
        }
    }

    if (!found)
        printf(" No matching contact found.\n");
}


//-------edit contact-------//
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
     // showing the contact list
    listContacts(addressBook);
    int choice;
    printf("Enter the serial number of the contact to edit: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > addressBook->contactCount) {
        printf("Invalid choice.\n");
        return;
    }
    //ask to option to edit name, phone or email
    int editChoice;
    printf("What do you want to edit?\n1. Name\n2. Phone\n3. Email\n Enter your choice: ");
    scanf("%d", &editChoice);
    if(editChoice < 1 || editChoice > 3) {
        printf("Invalid choice.\n");
        return;
    }
    switch (editChoice) {
        case 1: {
            // Edit Name
            char newName[50];
            int valid;
            do {
                printf("Enter new Name: ");
                scanf(" %[^\n]", newName);
                valid = validateName(newName);
            } 
            while (valid);
            strcpy(addressBook->contacts[choice - 1].name, newName);
            break;
        }
        case 2: {
            // Edit Phone
            long long newNum;
            char newPhone[15];
            int valid;
             do {
                printf("Enter new Mobile Number: ");
                scanf("%lld", &newNum);
                valid = validateNumber(newNum, newPhone);
            } 
            while (valid);
            strcpy(addressBook->contacts[choice - 1].phone, newPhone);
            break;
        }
        case 3: {
            // Edit Email
            char newEmail[50];
            int valid;
            do {
                printf("Enter new Email ID: ");
                scanf(" %[^\n]", newEmail);
                valid = validateEmail(newEmail);
            }
             while (valid);
             strcpy(addressBook->contacts[choice - 1].email, newEmail);
             break;
        }
        default:
            printf("Invalid choice.\n");
            return;
    }
    printf("Contact updated successfully!\n");


    
}
//---------delete contact---------//
void deleteContact(AddressBook *addressBook)
{
    // showing the contact list
    listContacts(addressBook);
    int choice;
    printf("Enter the serial number of the contact to delete: ");
    scanf("%d", &choice);
    if(choice < 1 || choice > addressBook->contactCount)
     {
        printf("Invalid choice.\n");
        return;
     }
    // Shift contacts to remove the selected contact
    for(int i = choice - 1; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("Contact deleted successfully!\n");
}