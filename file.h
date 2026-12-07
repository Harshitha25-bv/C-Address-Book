#ifndef FILE_H
#define FILE_H

#include "contact.h"

//File operations
void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif