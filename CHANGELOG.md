# Changelog

All notable changes to the **Address Book Management System** are documented in this file.

## [1.1.0] - 2026-12-06

### Fixed
- Fixed `edit_contact()` overwriting the wrong array index (`i` instead of `search_arr[ind - 1]`).
- Fixed stack buffer overflow in `delete_contact()` where `scanf("%s", &yn)` wrote into a single `char`.
- Fixed missing `return 0;` in `validate_mail()` when no characters precede `@`.
- Fixed missing default return value in `isunique()` and removed unused variable in `list_contacts()`.
- Added `scanf` field-width limits, array capacity/search-result bounds checks, `fopen` NULL checks, file-handle closure when saving 0 contacts, and stdin recovery on non-numeric menu input.
- Implemented `save_contacts()` declared in `contact.h` and wired it to `main.c`.

### Added
- `Makefile` with `all`, `run`, `test`, and `clean` targets.
- Unit tests (`tests/test_addressbook.c`) and CLI integration tests (`tests/test_cli.sh`).
- Repository documentation (`README.md`, `LICENSE`, `CONTRIBUTING.md`, `CHANGELOG.md`, `SECURITY.md`) and `.gitignore`.

## [1.0.0] - 2026-06-18

### Added
- Initial console-based Address Book Management System in C (`main.c`, `contact.c`, `contact.h`, `validate.c`, `validate.h`).
- Contact creation, search, edit, delete, display, input validation, duplicate checking, and CSV persistence (`storage.csv`).
