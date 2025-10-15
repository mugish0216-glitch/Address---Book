#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contacts.csv", "w");
    if (fptr == NULL) {
        printf("Error: unable to open the file for saving.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fptr);
    printf("Contacts saved successfully!\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contacts.csv", "r");
    if (fptr == NULL) {
        printf("No saved contacts found.\n");
        return;
    }

    addressBook->contactCount = 0;
    while (fscanf(fptr, "%49[^,],%19[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3) {
        addressBook->contactCount++;
        if (addressBook->contactCount >= MAX_CONTACTS) {
            printf("Warning: Maximum contacts reached.\n");
            break;
        }
    }

    fclose(fptr);
    printf("Contacts loaded successfully!\n");
}

void isvalidName(char name[]) 
{
    int flag;
    do 
    {
        printf("Enter the name: ");
        scanf(" %[^\n]", name);
        flag = 0;

        for (int i = 0; name[i]; i++) 
        {
            if (!isalpha(name[i]) && name[i] != ' ') 
            {
                flag = 1;
                printf("Invalid name! Only alphabets and spaces are allowed.\n");
                break;
            }
        }
    } while (flag != 0);
}
void isvalidPhone(AddressBook *addressBook, char phone[], int editIndex)
{
    int flag;
    do 
    {
        printf("Enter the phone number: ");
        scanf(" %[^\n]", phone);
        flag = 0;

        // 1. Check length
        if (strlen(phone) != 10) 
        {
            flag = 1;
            printf("Invalid phone! Phone number must be exactly 10 digits.\n");
            continue;
        }

        // 2. Check all digits
        for (int i = 0; phone[i]; i++) 
        {
            if (!isdigit(phone[i])) 
            {
                flag = 1;
                printf("Invalid phone! Only digits are allowed.\n");
                break;
            }
        }

        // 3. Check for duplicates (skip the contact being edited)
        if (flag == 0) 
        {
            for (int i = 0; i < addressBook->contactCount; i++) 
            {
                if (i == editIndex) continue;  // skip self
                if (strcmp(addressBook->contacts[i].phone, phone) == 0) 
                {
                    flag = 1;
                    printf("Invalid phone! This phone number already exists.\n");
                    break;
                }
            }
        }

    } while (flag != 0);
}

void isvalidEmail(AddressBook *addressBook, char email[], int editIndex)
{
    int flag;
    do 
    {
        printf("Enter the email: ");
        scanf(" %[^\n]", email);
        flag = 0;

        // 1: Must not start with @ or .
        if (email[0] == '@' || email[0] == '.') 
        {
            flag = 1;
            printf("Invalid email! Email should not start with @ or .\n");
            continue;
        }

        // 2. Only one '@'
        char *at = strchr(email, '@');
        if (at == NULL || strchr(at + 1, '@') != NULL) 
        {
            flag = 1;
            printf("Invalid email! Must contain exactly one @.\n");
            continue;
        }

        //  3: Local part (before @) must not end with '.'
        int local_len = at - email;
        if (local_len == 0 || email[local_len - 1] == '.') 
        {
            flag = 1;
            printf("Invalid email! Local part cannot end with '.'\n");
            continue;
        }

        //  4: Must have exactly one '.' after @
        char *dot = strchr(at + 1, '.');
        if (dot == NULL || strchr(dot + 1, '.') != NULL) 
        {
            flag = 1;
            printf("Invalid email! Must contain exactly one '.' after @.\n");
            continue;
        }

        //  5: Domain part (between @ and .) must be alphabets only
        for (char *p = at + 1; p < dot; p++) 
        {
            if (!isalpha((unsigned char)*p)) 
            {
                flag = 1;
                printf("Invalid email! Domain must contain only alphabets.\n");
                break;
            }
        }
        if (flag) continue;

        //  6: No spaces allowed
        for (int i = 0; email[i]; i++) 
        {
            if (isspace((unsigned char)email[i])) 
            {
                flag = 1;
                printf("Invalid email! No spaces allowed.\n");
                break;
            }
        }
        if (flag) continue;

        // 7: Duplicate check (skip self if editing)
        for (int i = 0; i < addressBook->contactCount; i++) 
        {
            if (i == editIndex) continue; // skip self
            if (strcmp(addressBook->contacts[i].email, email) == 0) 
            {
                flag = 1;
                printf("Invalid email! This email already exists.\n");
                break;
            }
        }

    } while (flag != 0);
}
