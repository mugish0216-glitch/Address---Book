#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "populate.h"
#include "file.h"

Contact searchResults[MAX_CONTACTS];       //Global variable
int resultCount = 0;  
int matchedIndexes[MAX_CONTACTS]; 

void listContacts(AddressBook *addressBook)
{
    printf("\n--- Address Book Contacts ---\n");
    printf("%-5s %-20s %-15s %-30s\n", "No.", "Name", "Phone", "Email");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++) {         //List the contact
        printf("%-5d %-20s %-15s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("---------------------------------------------------------------\n");
    printf("Total contacts: %d\n", addressBook->contactCount);
}
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;        //Initialize part
   // populateAddressBook(addressBook);     
}
void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook);         //Save and exit
    exit(EXIT_SUCCESS);       
}
void createContact(AddressBook *addressBook)
 {
    if (addressBook->contactCount >= MAX_CONTACTS) 
    {
        printf("\nAddress book is full!\n");
        return;
    }

    char name[50];
    isvalidName(name);

    char phone[20];
    isvalidPhone(addressBook, phone,-1);   // pass addressBook

    char email[50];
    isvalidEmail(addressBook, email,-1);   // pass addressBook

    int index = addressBook->contactCount;
    strcpy(addressBook->contacts[index].name, name);
    strcpy(addressBook->contacts[index].phone, phone);
    strcpy(addressBook->contacts[index].email, email);

    addressBook->contactCount++;
    printf("\nContact added successfully!\n");
}
void searchContact(AddressBook *addressBook) 
{
    if (addressBook->contactCount == 0)
   {
        printf("\nAddress book is empty! Nothing to search.\n");
        return;
   }
    char keyword[50];
    printf("Enter name/phone/email to search: ");
    scanf(" %[^\n]", keyword);
    resultCount = 0; 
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, keyword) == 0 ||
            strcmp(addressBook->contacts[i].phone, keyword) == 0 ||
            strcmp(addressBook->contacts[i].email, keyword) == 0) 
        {
            searchResults[resultCount++] = addressBook->contacts[i];
        }                                                               //search contact
    }
    if (resultCount == 0) 
    {
        printf("\nNo matching contact found.\n");
    } else 
    {
        printf("\nSearch Results (%d found):\n", resultCount);
        for (int i = 0; i < resultCount; i++) 
        {
            printf("%d. %-20s %-15s %-30s\n",
                   i + 1,
                   searchResults[i].name,
                   searchResults[i].phone,
                   searchResults[i].email);
        }
    }
}
 void editContact(AddressBook *addressBook) 
{
     if (addressBook->contactCount == 0) 
    {
        printf("\nAddress book is empty! Nothing to edit.\n");
        return;
    }
    char keyword[50];
    printf("Enter exact name/phone/email of contact to edit: ");
    scanf(" %[^\n]", keyword);
    resultCount = 0;
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, keyword) == 0 ||
            strcmp(addressBook->contacts[i].phone, keyword) == 0 ||
            strcmp(addressBook->contacts[i].email, keyword) == 0) 
        {
            searchResults[resultCount] = addressBook->contacts[i];
            matchedIndexes[resultCount] = i;                        // Edit contact
            resultCount++;
        }
    }
    if (resultCount == 0) 
    {
        printf("\nNo matching contact found to edit.\n");
        return;
    }
    printf("\nMatching Contacts:\n");
    for (int i = 0; i < resultCount; i++) 
    {
        printf("%d. %-20s %-15s %-30s\n",
               i + 1,
               searchResults[i].name,
               searchResults[i].phone,
               searchResults[i].email);
    }
    int choice;
    printf("\nEnter the number of the contact to edit: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > resultCount) 
    {
        printf("Invalid choice!\n");
        return;
    }
    int index = matchedIndexes[choice - 1];
    int option;
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &option);
    switch (option) 
    {
        case 1:
            isvalidName(addressBook->contacts[index].name);
            break;
        case 2:
            isvalidPhone(addressBook,addressBook->contacts[index].phone,index);
            break;
        case 3:
            isvalidEmail(addressBook,addressBook->contacts[index].email,index);
            break;
        default:
            printf("Invalid option!\n");
            return;
    }
    printf("\nContact updated successfully!\n");
}
void deleteContact(AddressBook *addressBook) 
{
    if (addressBook->contactCount == 0) 
    {
        printf("\nAddress book is empty! Nothing to delete.\n");
        return;
    }
    char keyword[50];
    printf("Enter exact name/phone/email of contact to delete: ");
    scanf(" %[^\n]", keyword);
    resultCount = 0;
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        if (strcmp(addressBook->contacts[i].name, keyword) == 0 ||
            strcmp(addressBook->contacts[i].phone, keyword) == 0 ||
            strcmp(addressBook->contacts[i].email, keyword) == 0) 
        {
            searchResults[resultCount] = addressBook->contacts[i];
            matchedIndexes[resultCount] = i; 
            resultCount++;                                             //Delete contact
        }
    }
    if (resultCount == 0) 
    {
        printf("\nNo matching contact found to delete.\n");
        return;
    }
    printf("\nMatching Contacts:\n");
    for (int i = 0; i < resultCount; i++) 
    {
        printf("%d. %-20s %-15s %-30s\n",
               i + 1,
               searchResults[i].name,
               searchResults[i].phone,
               searchResults[i].email);
    }
    int choice;
    printf("\nEnter the number of the contact to delete: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > resultCount) 
    {
        printf("Invalid choice!\n");
        return;
    }
    int index = matchedIndexes[choice - 1];
    for (int i = index; i < addressBook->contactCount - 1; i++) 
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("\nContact deleted successfully!\n");
}

