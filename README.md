# Address Book Management System

A menu-driven Address Book Management System developed using **C programming** to manage contact information efficiently. The application supports creating, searching, editing, deleting, displaying and storing contacts using file handling.

## Project Information

| Detail | Description |
|---|---
| Project | Address Book Management System |
| Language | C |
| Project Started | 01 August 2026 |
| Project Completed | 30 August 2026 |
| Maximum Contacts | 100 |
| Data Storage | CSV File |

## Features

- **Create Contact:** Add a new contact with name, phone number and email.
- **Search Contact:** Search using name, phone number or email.
- **Edit Contact:** Update the name, phone number or email of an existing contact.
- **Delete Contact:** Remove a selected contact after confirmation.
- **List Contacts:** Display all contacts in alphabetical order using Bubble Sort.
- **Input Validation:** Validate names, phone numbers and email addresses.
- **Duplicate Checking:** Prevent duplicate phone numbers and email addresses.
- **File Handling:** Save and retrieve contact details using a CSV file.
- **Data Persistence:** Retain saved contacts between program executions.

## Technologies and Concepts Used

- C Programming
- Structures and Arrays
- Pointers
- Functions and Modular Programming
- String Handling
- Input Validation
- Searching and Sorting Algorithms
- File Handling
- CSV Data Storage

## Project Structure

```text
C-Address-Book/
│
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
├── README.md
└── contacts.csv  (generated at runtime)
```

## Compilation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/Harshitha25-bv/C-Address-Book.git
```

### 2. Navigate to the project directory

```bash
cd C-Address-Book
```

### 3. Compile the source files

```bash
gcc main.c contact.c file.c -o addressbook
```

### 4. Run the application

**Linux / Git Bash:**

```bash
./addressbook
```

**Windows Command Prompt:**

```bash
addressbook.exe
```

## Data Storage

Contact details are stored in `contacts.csv`.

The application saves the contact count followed by individual contact records. Existing contacts are loaded when the application starts, and updated contact information is saved when the user selects Save and Exit.

## Learning Outcomes

Through this project, I gained practical experience in:

- Designing modular C applications.
- Working with structures and pointers.
- Implementing CRUD operations.
- Performing input validation and duplicate checking.
- Implementing Bubble Sort for alphabetical listing.
- Managing files and persistent data using C file handling.

---

**Developed by Harshitha Bharadwaj V**

*Electronics and Communication Engineering*
