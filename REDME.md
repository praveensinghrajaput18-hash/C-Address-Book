# 📒 Address Book Management System in C

A simple, menu-driven **Address Book Management System** developed using the C programming language. This project helps practise core C programming concepts, including structures, pointers, file handling, string manipulation, and input validation.

## ✨ Features

### 1. Create Contact

* Add new contacts to the address book.
* Validate phone numbers, names, and email addresses before saving.

### 2. Search Contact

* Search contacts using:

  * Name
  * Phone number
  * Email address
* Navigate through search options using a menu.
* Modify search criteria when needed.

### 3. Edit Contact

* Update an existing contact's name, phone number, or email address.

### 4. Delete Contact

* Remove a contact from the address book.
* Ask for confirmation (`y/n`) before deleting a contact.

### 5. List Contacts

* Display all stored contacts in a neatly formatted table.

### 6. File Persistence

* Load existing contacts from `contacts.txt` when initializing the address book.
* Save contact records to `contacts.txt` so they can be retained between program executions.

## ✅ Input Validation

The application validates contact details according to the following rules.

### Phone Number

* Must contain exactly 10 digits.
* Must start with `6`, `7`, `8`, or `9`.
* Must contain digits only.

### Name

* Must contain alphabetic characters only.

### Email Address

* Must contain an `@` symbol.
* Must not start with `@`.
* Must end with `.com`.

## 🗂️ Project Structure

```text
AddressBook/
├── main.c          # Entry point and main menu
├── contact.c       # Contact operations and validation functions
├── contact.h       # Structure definitions and function declarations
├── contacts.txt    # File used to store contact records
└── README.md       # Project documentation
```

## 🛠️ Technologies Used

* **Programming Language:** C
* **Header Files:** `stdio.h`, `string.h`, `ctype.h`
* **Concepts:** Structures, pointers, functions, file handling, string manipulation, and input validation
* **Compiler:** GCC

## ⚙️ How to Compile and Run

### Prerequisites

* GCC compiler installed on your system.
* A terminal or command prompt.

### 1. Clone the Repository

```bash
git clone <your-repository-url>
```

Navigate to the project directory:

```bash
cd AddressBook
```

### 2. Compile the Program

```bash
gcc main.c contact.c -o addressbook
```

### 3. Run the Program

**Windows (PowerShell):**

```powershell
.\addressbook.exe
```

**Linux / macOS:**

```bash
./addressbook
```

> **Note:** Make sure `main.c` and `contact.c` are in the same directory. If your implementation file has a different name, update the compilation command accordingly.

## 💻 Example

```text
========== ADDRESS BOOK ==========
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Save and Exit
Enter your choice:
```

*The displayed menu may vary depending on your implementation.*

## 📚 What I Learned

Through this project, I practised:

* Using `struct` to represent contact information.
* Working with pointers to pass structures to functions.
* Reading and writing files using `fopen()`, `fscanf()`, `fprintf()`, and `fclose()`.
* Manipulating strings using functions from `string.h`.
* Validating input using functions from `ctype.h`.
* Dividing a C program into header and source files.
* Implementing CRUD operations: Create, Read, Update, and Delete.
* Designing a menu-driven command-line application.

## 🚀 Future Improvements

* Improve email validation to support additional valid email formats.
* Add support for names containing spaces.
* Prevent duplicate phone numbers and email addresses.
* Improve error handling for file operations.
* Add sorting options for contacts.

## 👨‍💻 Author

Gitub:praveensinghrajaput18-hash

Developed as a C programming project to strengthen fundamental programming skills.
