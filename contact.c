#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "file.h"

//Initializes the address book and loads saved contacts
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook); // if contacts.csv available then we will read saved contacts and update contactCount, if there is no contacts exist initially we program starts then it remains same as 0 as we had initialized the value 
}
//creates a new contact after validating the details
void createContact(AddressBook *addressBook)
{
    char name[50];
    char phone[11];
    char email[50];

    if(addressBook->contactCount == MAX_CONTACTS)
    {
        printf("Address Book is Full\n");
        return;
    }
    inputValidName(name);
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);

    inputValidPhone(phone, addressBook,-1);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);

    inputValidEmail(email, addressBook,-1);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);

    addressBook->contactCount++;

    printf("\nContact Added Successfully.\n\n");
}
//takes name input until a valid name is entered 
void inputValidName(char *name)
{
    int valid;

    do
    {
        printf("Enter the name : ");
        scanf(" %49[^\n]", name);//reads a maximum of 49 characters , then automatically add '\0'

        valid = validate_name(name);

    } while(valid == 0);
}
//checks whether the name contains only valid characters 
int validate_name(char *name)
{
    int i = 0;

    while(name[i] != '\0')
    {
        if(!((name[i] >= 'A' && name[i] <= 'Z') ||
             (name[i] >= 'a' && name[i] <= 'z') ||
             name[i] == ' '))
        {
            printf("\nERROR : Invalid name\n");
            return 0;
        }

        i++;
    }

    return 1;
}
//takes phone input until a valid and unique number is entered 
void inputValidPhone(char *phone, AddressBook *addressBook,int index)
{
    char input[20];
    int valid;

    do
    {
        printf("Enter the phone number : ");
        scanf("%19s", input);

        valid = validate_phone(input);

        if(valid == 1)
        {
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(i != index && strcmp(input, addressBook->contacts[i].phone) == 0)
                {
                    printf("\nERROR : Phone number already exists.\n");
                    valid = 0;
                    break;
                }
            }
        }
        if(valid==1)
        {
            strcpy(phone,input);
        }

    } while(valid == 0);
}
//checks whether the phone number contains exactly 10 digits
int validate_phone(char *phone)
{
    int i = 0;

    while(phone[i] != '\0')
    {
        if(phone[i] < '0' || phone[i] > '9')
        {
            printf("\nERROR : Phone number should contain only digits.\n");
            return 0;
        }

        i++;
    }

    if(i != 10)
    {
        printf("\nERROR : Phone number should contain exactly 10 digits.\n");
        return 0;
    }

    return 1;
}
// Takes email input until a valid and unique email is entered
void inputValidEmail(char *email, AddressBook *addressBook, int index)
{
    char input[100];
    int valid;

    do
    {
        printf("Enter the Email : ");
        scanf("%99s", input);

        valid = validate_email(input);

        if(valid == 1)
        {
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(i != index && strcmp(input, addressBook->contacts[i].email) == 0)
                {
                    printf("\nERROR : Email already exists.\n");
                    valid = 0;
                    break;
                }
            }
        }

        if(valid == 1)
        {
            strcpy(email, input);
        }

    } while(valid == 0);
}
// Checks whether the email format is valid
int validate_email(char *email)
{
    int at = -1;
    int dot = -1;
    int at_count = 0;
    int i = 0;

    while(email[i] != '\0')
    {
        if(email[i] == '@')
        {
            at = i;
            at_count++;
        }
        else if(email[i] == '.')
        {
            dot = i;
        }
        else if(!((email[i] >= 'a' && email[i] <= 'z') ||
                  (email[i] >= '0' && email[i] <= '9') ||
                  email[i] == '_'))
        {
            printf("\nERROR : Invalid Email\n");
            return 0;
        }

        i++;
    }

    if(at_count != 1)
    {
        printf("\nERROR : Invalid Email Format\n");
        return 0;
    }

    if(at == 0)
    {
        printf("\nERROR : Invalid Email Format\n");
        return 0;
    }

    if(dot <= at + 1)
    {
        printf("\nERROR : Invalid Email Format\n");
        return 0;
    }

    return 1;
}

//2.SEARCH

//searches for a contact by name,phone number or email
void searchContact(AddressBook *addressBook)
{
    int choice;

    printf("\nSearch Contact By\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice : ");

    if(scanf("%d", &choice) != 1)
    {
    printf("Invalid Choice\n");
    while(getchar() != '\n');
    return;
    }

    switch(choice)
    {
        case 1:
            search_by_name(addressBook);
            break;

        case 2:
            search_by_phone(addressBook);
            break;

        case 3:
            search_by_email(addressBook);
            break;

        default:
            printf("\nInvalid Choice\n");
    }
}

//searches for a contact and returns its index
int searchContactIndex(AddressBook *addressBook)
{
    int choice;
    int index = -1;

    printf("\nSearch Contact By\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice : ");

    if(scanf("%d", &choice) != 1)
    {
    printf("Invalid Choice\n");
    while(getchar() != '\n');
    return -1;
    }

    switch(choice)
    {
        case 1:
            index = search_by_name(addressBook);
            break;

        case 2:
            index = search_by_phone(addressBook);

            break;

        case 3:
            index = search_by_email(addressBook);
            break;

        default:
            printf("\nInvalid Choice\n");
    }

    return index;
}
//searches contacts using name
int search_by_name(AddressBook *addressBook)
{
    char name[50];
    int count = 0;
    int index = -1;

    printf("Enter the name : ");
    scanf(" %49[^\n]", name);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, name) != NULL)
        {
            printf("\nContact %d\n", i + 1);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            count++;
            index = i;
        }
    }

    if(count == 0)
    {
        printf("\nContact Not Found\n");
        return -1;
    }

    if(count == 1)
    {
        return index;
    }

    printf("\nMultiple contacts found.\n");
    printf("\nPlease search using Phone Number.\n");

    return search_by_phone(addressBook);
}
//searches for a contact using the phone number 
int search_by_phone(AddressBook *addressBook)
{
    char phone[20];

    printf("Enter the phone number : ");
    scanf("%19s", phone);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            printf("\nContact %d\n", i + 1);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            return i;
        }
    }

    printf("\nContact Not Found\n");
    return -1;
}
//searches for a contact using email
int search_by_email(AddressBook *addressBook)
{
    char email[50];

    printf("Enter the email : ");
    scanf("%49s", email);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(email, addressBook->contacts[i].email) == 0)
        {
            printf("\nContact %d\n", i + 1);
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            return i;
        }
    }

    printf("\nContact Not Found\n");
    return -1;
}

//3.EDIT

// Edits the details of an existing contact
void editContact(AddressBook *addressBook)
{
    int index;

    index = searchContactIndex(addressBook);

    if(index == -1)
    {
        return;
    }

    editField(addressBook, index);
}
// Selects which contact field needs to be edited
void editField(AddressBook *addressBook, int index)
{
    int choice;

    printf("\nEdit Field\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice : ");

    if(scanf("%d", &choice) != 1)
    {
    printf("Invalid Choice\n");
    while(getchar() != '\n');
    return;
    }

    switch(choice)
    {
        case 1:
            editName(addressBook, index);
            break;

        case 2:
            editPhone(addressBook, index);
            break;

        case 3:
            editEmail(addressBook, index);
            break;

        default:
            printf("\nInvalid Choice\n");
    }
}
// Updates the name of the selected contact
void editName(AddressBook *addressBook, int index)
{
    char name[50];

    inputValidName(name);

    strcpy(addressBook->contacts[index].name, name);

    printf("\nName Updated Successfully.\n");
}
// Updates the phone number of the selected contact
void editPhone(AddressBook *addressBook, int index)
{
    char phone[11];

    inputValidPhone(phone, addressBook,index);

    strcpy(addressBook->contacts[index].phone, phone);

    printf("\nPhone Number Updated Successfully.\n");
}
// Updates the email of the selected contact
void editEmail(AddressBook *addressBook, int index)
{
    char email[50];

    inputValidEmail(email, addressBook,index);

    strcpy(addressBook->contacts[index].email, email);

    printf("\nEmail Updated Successfully.\n");
}

//4.DELETE

// Deletes a contact from the address book
void deleteContact(AddressBook *addressBook)
{
    int index;
    char choice;

    index = searchContactIndex(addressBook);

    if(index == -1)
    {
        return;
    }

    printf("\nAre you sure you want to delete this contact? (Y/N): ");
    scanf(" %c", &choice);

    if(choice == 'Y' || choice == 'y')
    {
        deleteIndex(addressBook, index);
    }
    else
    {
        printf("Contact not deleted.\n");
    }
}
// Removes the selected contact and shifts the remaining contacts
void deleteIndex(AddressBook *addressBook, int index)
{
    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("\nContact Deleted Successfully.\n");
}

//5. listing 

// Displays all contacts in alphabetical order
void listContacts(AddressBook *addressBook)
{
    if(addressBook->contactCount == 0)
    {
        printf("Address Book is Empty.\n");
        return;
    }

    Contact temp[MAX_CONTACTS];

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        temp[i] = addressBook->contacts[i];
    }

    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(strcmp(temp[j].name, temp[j + 1].name) > 0)
            {
                Contact swap;

                swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }

    printf("\n--------------------------------------------------------------------------\n");
    printf("%-5s %-20s %-12s %-30s\n", "No.", "Name", "Phone", "Email");
    printf("--------------------------------------------------------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-5d %-20s %-12s %-30s\n",
               i + 1,
               temp[i].name,
               temp[i].phone,
               temp[i].email);
    }

    printf("--------------------------------------------------------------------------\n");
}