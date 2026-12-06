# Security Policy

## Scope & Data Handling

This application is a local, offline console program written in C that stores contact details in a plain-text CSV file (`storage.csv`) in the working directory.

- No network connections, credentials, tokens, or external services are used.
- `storage.csv` is not encrypted; avoid storing sensitive secrets inside contact fields.

## Memory & Input Safety Measures

- Fixed-size buffers (`name[20]`, `number[11]`, `mail[20]`) use bounded `scanf` format specifiers to prevent stack buffer overflows.
- Contact storage is bounded at `100` contacts and search matches at `15` entries.
- File operations check for `NULL` pointers before reading or writing `storage.csv`.

## Reporting a Vulnerability

If you discover a memory safety issue, crash, or validation bypass, please open an issue in the repository with steps to reproduce and expected behavior.
