# Address Book Management System

[![C Build & Test](https://github.com/mahiS2405/address-book-management-system/actions/workflows/ci.yml/badge.svg)](https://github.com/mahiS2405/address-book-management-system/actions/workflows/ci.yml)

A lightweight, menu-driven console contact manager written in C (`C11`) with input validation, duplicate prevention, ANSI color-coded terminal output, and persistent CSV file storage.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Key Features](#key-features)
- [Demonstrations](#demonstrations)
- [Technology Stack](#technology-stack)
- [Project Architecture](#project-architecture)
- [Project Folder Structure](#project-folder-structure)
- [Installation and Setup](#installation-and-setup)
- [How to Run](#how-to-run)
- [Usage Guide](#usage-guide)
- [Working Methodology](#working-methodology)
- [Testing](#testing)
- [Future Improvements](#future-improvements)
- [Author](#author)
- [License](#license)

---

## Project Overview

The **Address Book Management System** (`addbook`) is a console-based C application designed to manage personal or professional contacts directly from the terminal. It solves the problem of storing, querying, updating, and persisting structured contact records without requiring an external database engine.

On startup, the application automatically loads existing records from `storage.csv` into an in-memory `AddressBook` structure (up to 100 contacts) and creates `storage.csv` if it does not already exist. Users interact through a color-coded CLI menu to add, search, edit, display, delete, and save contacts.

---

## Key Features

- **Add Contacts**: Store contact name (up to 19 chars), 10-digit mobile number, and email address (up to 19 chars), with batch entry (`Add more Contacts? [Y/N]`).
- **Input Validation**:
  - **Name**: Non-empty; alphabetic characters and spaces only.
  - **Mobile Number**: Digits only, exact length of 10 digits.
  - **Email Address**: Must be lowercase, contain exactly one `@` and one `.com`, include characters before `@` and a domain between `@` and `.com`, and allow only alphanumeric characters, `@`, and `.`.
- **Duplicate Prevention**: Prevents adding or updating contacts with an already-existing mobile number or email address via `isunique()`.
- **Substring Search**: Search contacts by partial or full match across **Name**, **Mobile Number**, or **Email ID** (returning up to 15 matching results per query).
- **Edit Contacts**: Search for a contact, select it by displayed index, and update its name, mobile number, or email ID with full validation.
- **Delete Contacts**: Search for a contact, preview its details, confirm deletion (`[Y/N]`), and shift remaining entries in memory.
- **Tabular Display**: View all stored contacts in an indexed console table.
- **CSV Persistence**: Automatically restores contacts from `storage.csv` at launch and saves updated records on demand (`Save contact`).

---

## Demonstrations

No screenshot images or screen recordings are currently included in this repository. Below is the actual interactive CLI menu rendered by the program:

```text
>>> you have 0 contacts to restore !!!
Address book menu
1.Add contact
2.search contact
3.Edit contact
4.Delete contact
5.Display contact
6.Save contact
7.Save & Exit
8.Exit
Enter the option >>
```

---

## Technology Stack

| Category | Technology / Tool | Purpose |
| :--- | :--- | :--- |
| Language | C (`-std=c11`) | Core application logic and data structures |
| Standard Libraries | `stdio.h`, `ctype.h`, `string.h` | Console I/O, file I/O, validation, string matching |
| Terminal Styling | ANSI Escape Sequences (`\033[...m`) | Color-coded prompts, status messages, and tables |
| Compiler | GCC (`gcc`) | Building executable and unit tests |
| Build System | GNU Make (`Makefile`) | Automated build, run, test, and clean targets |
| Storage | CSV (`storage.csv`) | Flat-file persistence with `#<count>` header |
| Testing | C `assert.h` + POSIX `sh` | Unit tests and end-to-end CLI integration tests |

---

## Project Architecture

The codebase is modularized into three primary layers:

1. **Application Driver (`main.c`)**: Initializes `AddressBook`, loads `storage.csv`, runs the interactive menu loop, and dispatches user actions.
2. **Contact Operations (`contact.h`, `contact.c`)**: Defines `Contacts` and `AddressBook` structures, ANSI color macros (`SET_COLOR`), and implements CRUD and persistence operations (`create_contact`, `list_contacts`, `search_contacts`, `edit_contact`, `delete_contact`, `save_contacts`).
3. **Validation & Helpers (`validate.h`, `validate.c`)**: Implements input validators (`validate_name`, `validate_number`, `validate_mail`), uniqueness checks (`isunique`), substring search (`search`), record printing (`print_details`), and array compaction (`moveback`).

```mermaid
flowchart TD
    A["Program Start (main.c)"] --> B{"storage.csv exists?"}
    B -- No --> C["Create storage.csv (#0)"]
    B -- Yes --> D["Restore contacts into AddressBook"]
    C --> E["Main Menu Loop"]
    D --> E
    E --> F["1. Add Contact -> create_contact()"]
    E --> G["2. Search Contact -> search_contacts()"]
    E --> H["3. Edit Contact -> edit_contact()"]
    E --> I["4. Delete Contact -> delete_contact()"]
    E --> J["5. Display Contact -> list_contacts()"]
    E --> K["6. Save Contact -> save_contacts()"]
    E --> L["7. Save & Exit -> save_contacts() & return"]
    E --> N["8. Exit"]
    F --> M["validate.c (validate_* & isunique)"]
    G --> M
    H --> M
    I --> M
    K --> O["Write #count + CSV rows to storage.csv"]
    L --> O
```

---

## Project Folder Structure

```text
addbook/
├── main.c                  # Entry point, CSV startup restore, main menu loop
├── contact.h               # Contacts & AddressBook structs, color macros, CRUD declarations
├── contact.c               # Implementations of add, list, search, edit, delete, and save
├── validate.h              # Declarations for validation, search, and helper functions
├── validate.c              # Validation rules, uniqueness check, search, and array shift
├── storage.csv             # Persistent CSV contact store (starts with '#0' when empty)
├── Makefile                # Build, run, test, and clean automation
├── tests/
│   ├── test_addressbook.c  # Unit tests for validation, search, uniqueness, and deletion
│   └── test_cli.sh         # End-to-end CLI integration tests in an isolated temp directory
├── .github/
│   └── workflows/
│       └── ci.yml          # GitHub Actions CI workflow (build & test on Ubuntu)
├── .gitignore              # Excludes binaries, object files, and editor/OS artifacts
├── LICENSE                 # MIT License
├── CHANGELOG.md            # Version history and notable fixes
├── CONTRIBUTING.md         # Guidelines for contributing
├── SECURITY.md             # Security policy and input/memory boundaries
└── README.md               # Project documentation
```

---

## Installation and Setup

### Prerequisites

- **C Compiler**: `gcc` (tested with GCC 13.3.0 on Linux / WSL)
- **Build Tool**: GNU `make` (optional; you can also invoke `gcc` directly)
- **Terminal**: Any ANSI-capable terminal (Linux, macOS, WSL, or Windows Terminal)

### Setup

1. Clone the repository:

   ```bash
   git clone <repository-url>
   cd addbook
   ```

2. Build the executable:

   ```bash
   make
   ```

   Or compile manually without `make`:

   ```bash
   gcc -Wall -Wextra -std=c11 main.c contact.c validate.c -o addbook
   ```

> **Note:** This application uses local CSV file storage (`storage.csv`) and does not require a database server or environment variables.

---

## How to Run

Using `make`:

```bash
make run
```

Or run the compiled binary directly:

```bash
./addbook
```

---

## Usage Guide

1. **Add a Contact (Option `1`)**:
   - Enter a name containing alphabets/spaces (e.g., `Alice`).
   - Enter a unique 10-digit phone number (e.g., `9876543210`).
   - Enter a unique lowercase `.com` email address (e.g., `alice@mail.com`).
   - Choose `Y` to add another contact or `N` to return to the menu.

2. **Search a Contact (Option `2`)**:
   - Choose search criterion: `1. Name`, `2. Mobile number`, or `3. Mail ID`.
   - Enter a keyword (partial match supported, e.g., `Ali`).

3. **Edit a Contact (Option `3`)**:
   - Search for the contact by name, number, or email.
   - Enter the displayed match index (starting from `1`).
   - Choose the field to update (`1. Name`, `2. Mobile number`, `3. Mail ID`) and enter the new validated value.

4. **Delete a Contact (Option `4`)**:
   - Search for the contact, select its displayed index, and confirm deletion (`Y/N`).

5. **Display All Contacts (Option `5`)**:
   - Lists all contacts currently loaded in memory with index, name, number, and email.

6. **Save Contacts (Option `6`)**, **Save & Exit (Option `7`)**, or **Exit Without Saving (Option `8`)**:
   - Option `6` writes `#<count>` followed by `name, number, mail` lines to `storage.csv` and returns to the menu so you can continue working.
   - Option `7` saves all contacts to `storage.csv` and exits the program.
   - Option `8` exits immediately without overwriting `storage.csv`.

### `storage.csv` File Format

```csv
#2
Alice, 9876543210, alice@mail.com
Bob, 9876543211, bob@mail.com
```

---

## Working Methodology

1. **Startup & Restoration**: `main()` opens `storage.csv` in read mode (`"r"`). If missing, it creates the file with `"#0\n"`. It reads `#<contact_count>` and parses up to 100 CSV records into `AddressBook.contact_details`.
2. **Input Processing**: Menu selections and contact fields are read using bounded `scanf` specifiers (`%19[^\n]`, `%10[^\n]`, `%19s`) and line-buffer clearing to prevent buffer overflows and infinite loops on malformed input.
3. **Validation Pipeline**: Every new or edited field passes through `validate_name()`, `validate_number()`, or `validate_mail()`, and phone/email fields are verified against existing entries with `isunique()`.
4. **Search Indexing**: `search()` scans `contact_details` using `strstr()`, stores matching array indices in `search_arr[15]`, and returns the match count.
5. **In-Memory Deletion**: `moveback()` overwrites the deleted slot by shifting subsequent `Contacts` elements left by one index and decrementing `contact_count`.
6. **Persistence**: `save_contacts()` rewrites `storage.csv` with the updated `#<contact_count>` header and all active contact rows.

---

## Testing

Run the full automated unit and CLI integration test suite using:

```bash
make test
```

What `make test` runs:
- **Unit Tests (`tests/test_addressbook.c`)**: Verifies `validate_name`, `validate_number`, `validate_mail`, `isunique`, `search`, and `moveback` assertions.
- **CLI Integration Tests (`tests/test_cli.sh`)**: Executes the compiled `addbook` binary inside an isolated temporary directory to test adding, searching, editing, deleting, CSV persistence/restoration, and invalid menu input handling.

To remove build artifacts:

```bash
make clean
```

---

## Future Improvements

- Support dynamic memory allocation (`malloc`/`realloc`) instead of the fixed 100-contact limit and 15-result search cap.
- Support longer names/email addresses and top-level domains beyond `.com` (e.g., `.org`, `.in`, `.edu`).
- Add case-insensitive search and sorting options (alphabetical by name).
- Support RFC-4180 CSV quoting/escaping if commas are introduced in fields.

---

## Author

**Mahesh Sindam**

---

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.
