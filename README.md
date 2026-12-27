# Address Book

A command-line Address Book application written in C for managing contact information. It stores contact records in a CSV file and helps organize and maintain them.

## Features

- **Create Contact:** Add a new contact with name, phone number and email address.
- **Search Contact:** Find contacts by name, phone number or email address.
- **Edit Contact:** Update contact information.
- **Delete Contact:** Remove a contact.
- **List Contacts:** Display all saved contacts.
- **Sort Contacts:** Sort by name, phone number or email address in ascending or descending order.

## Input Validation

- Phone numbers must contain exactly 10 digits and must be unique.
- Email addresses must be lowercase and unique, with exactly one `@` symbol and at least one `.` after it.

## Data Storage

- Contact records are stored in a CSV file (`contacts.csv`).
- Existing contacts are loaded when the application starts.
- Changes are saved when the application exits, so unsaved changes are lost if it closes unexpectedly.

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main function, menu and program flow |
| `contact.c` | Contact management function definitions |
| `contact.h` | Contact structure and function declarations |
| `file.c` | File loading and saving implementation |
| `file.h` | File handling function declarations |

## Compilation

Compile with GCC:

```bash
gcc -Wall -Wextra main.c contact.c file.c -o address-book
```

## Execution

```bash
./address-book
```

## Technologies

- C Programming Language
- GCC Compiler
- File Handling (CSV)
- Git and GitHub

---

**Author:** Mahesh Pareta
