# Address-Book# 9thix – Address Book Management System

## 📌 Project Overview

The **Address Book Management System** is a menu-driven application developed using the C programming language. It allows users to manage contact information efficiently through simple operations.

The application stores contact details such as name, phone number, and email address. Users can add, search, edit, delete, and view contacts. Contact information is saved in a text file so that the data can be loaded when the application is started again.

## ✨ Features

- **Add Contact:** Add a new contact with name, phone number, and email address.
- **Search Contact:** Search for contacts using name, phone number, or email ID.
- **Edit Contact:** Modify existing contact information.
- **Delete Contact:** Delete unwanted contacts.
- **List Contacts:** Display all saved contacts.
- **Data Validation:** Validate phone numbers and email addresses.
- **File Handling:** Save and load contact information using a text file.

## 🛠️ Technologies Used

- Programming Language: C
- Concepts: Structures, Pointers, Functions, Arrays, Strings
- File Handling: File operations (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Compiler: GCC

## 📂 Project Structure

```text
9thix/
│
├── main.c
├── addressbook.c
├── addressbook.h
├── Contact.txt
└── README.md
```

### File Description

| File | Description |
|---|---|
| `main.c` | Contains the main function and menu-driven operations. |
| `addressbook.c` | Implements contact management functions. |
| `addressbook.h` | Contains structure definitions and function declarations. |
| `Contact.txt` | Stores contact information. |
| `README.md` | Project documentation. |

## ⚙️ How to Compile and Run

### Step 1: Clone the Repository

```bash
git clone <your-repository-url>
```

### Step 2: Navigate to the Project Folder

```bash
cd 9thix
```

### Step 3: Compile the Program

```bash
gcc -D_GNU_SOURCE main.c addressbook.c -o addressbook
```

### Step 4: Run the Program

```bash
./addressbook
```

## 📋 Application Menu

```text
Address Book Menu:

1. Add/Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit

Enter your choice:
```

## 📖 Concepts Learned

This project demonstrates the practical implementation of:

- Structures in C
- Array of structures
- Pointers and passing structures to functions
- User-defined functions
- String manipulation
- Conditional statements and loops
- File handling
- Data validation
- Searching and deleting records

## 🎯 Project Objective

The main objective of this project is to develop a simple contact management application while gaining practical experience in C programming, modular programming, data handling, and file operations.

## 👨‍💻 Author

**Adithyan Remesh**

Project: 9thix

Language: C Programming

---

*This project was developed as a practical implementation of fundamental C programming concepts.*
