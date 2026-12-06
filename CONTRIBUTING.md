# Contributing to Address Book Management System

Thank you for your interest in contributing to this project!

## Development Workflow

1. Fork the repository and create a new branch from `main`:
   ```bash
   git checkout -b feat/your-feature-name
   ```
2. Make focused changes that preserve existing CLI behavior and C11 compatibility.
3. Ensure the project compiles cleanly with zero warnings (`-Wall -Wextra -std=c11`) and passes all tests:
   ```bash
   make clean && make test
   ```
4. Follow [Conventional Commits](https://www.conventionalcommits.org/) for commit messages (e.g., `feat:`, `fix:`, `docs:`, `test:`, `chore:`).
5. Submit a Pull Request describing the problem solved and verification performed.

## Code Guidelines

- Avoid unbounded `scanf` calls (`%s`, `%[^\n]`); always specify field widths matching buffer sizes.
- Check `fopen()` return values before reading or writing files.
- Add unit or CLI integration tests under `tests/` for any new functionality or bug fix.
