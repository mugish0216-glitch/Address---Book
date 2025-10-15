#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];                  
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

extern Contact searchResults[MAX_CONTACTS];
extern int resultCount;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

// validation check 
void isvalidName(char name[]);                                // only needs name
void isvalidPhone(AddressBook *addressBook, char phone[],int editIndex);    //  needs addressBook for duplicate check
void isvalidEmail(AddressBook *addressBook, char email[],int editIndex);    //  needs addressBook for duplicate check

#endif
