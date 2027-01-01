# Bank Project

A console-based bank client management system written in C++, built as a learning project to practice structs, vectors, file handling, and menu-driven program design.

## Features

From the main menu, the program lets you:

1. **Show Client List** — display all clients in a formatted table (account number, PIN code, name, phone, and balance).
2. **Add New Client** — add one or more clients, with a check that the account number does not already exist.
3. **Delete Client** — find a client by account number, review their details, and confirm before deleting.
4. **Update Client Info** — change a client's PIN code, name, phone, and account balance.
5. **Find Client** — look up a client by account number and view their card.
6. **Exit**

Each client record stores an account number, PIN code, name, phone number, and account balance. Records are saved to a plain text file (`Client.text`) and loaded again when the program runs, so data persists between sessions.

## Tech Stack

- **Language:** C++
- **Standard library:** `<iostream>`, `<string>`, `<vector>`, `<fstream>`, `<iomanip>`
- **IDE / build:** Visual Studio solution (`Bank Project.sln`)

## Project Structure

```text
Bank Project.sln
Bank Project/
└── Bank Project.cpp   # the whole program: menu, client CRUD, and file storage
```

## How to Run

### With Visual Studio

1. Clone the repository:

   ```bash
   git clone https://github.com/moHeno0/Bank-Project.git
   ```

2. Open `Bank Project.sln` in Visual Studio.
3. Build and run the project (F5).

### With a C++ compiler

Compile the single source file and run the executable:

```bash
g++ -std=c++17 -o bank "Bank Project/Bank Project.cpp"
./bank
```

> Note: the program reads and writes `Client.text` in the working directory it is launched from.

## Notes

This is an educational project for practicing core C++ concepts — it is not intended for real banking use.
