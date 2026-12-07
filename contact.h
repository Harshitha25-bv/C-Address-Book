#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[11];
    char email[50];
} Contact;

typedef struct
{
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;


//Basic operations
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);

//Initialization
void initialize(AddressBook *addressBook);

//Create
void inputValidName(char *name);
int validate_name(char *name);

void inputValidPhone(char *phone, AddressBook *addressBook, int index);
int validate_phone(char *phone);

void inputValidEmail(char *email, AddressBook *addressBook, int index);
int validate_email(char *email);

//Search
int searchContactIndex(AddressBook *addressBook);
int search_by_name(AddressBook *addressBook);
int search_by_phone(AddressBook *addressBook);
int search_by_email(AddressBook *addressBook);

//Edit
void editField(AddressBook *addressBook, int index);
void editName(AddressBook *addressBook, int index);
void editPhone(AddressBook *addressBook, int index);
void editEmail(AddressBook *addressBook, int index);

//Delete
void deleteIndex(AddressBook *addressBook, int index);

#endif