#!/bin/sh
set -e

BIN_PATH="$(pwd)/addbook"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

cd "$TMP_DIR"

# 1. Add two contacts, save (option 6 returns to menu), edit 1st match, delete 2nd, Save & Exit (option 7)
printf "1\nAlice\n9876543210\nalice@mail.com\ny\nBob\n9876543211\nbob@mail.com\nn\n6\n2\n1\nAlice\nn\n3\n1\nAlice\n1\n1\nAlicia\nn\n4\n1\nBob\n1\ny\nn\n7\n" | "$BIN_PATH" >/dev/null

# Verify storage.csv contains #1 and updated Alicia (and Bob was deleted)
grep -q "^#1$" storage.csv
grep -q "^Alicia, 9876543210, alice@mail.com$" storage.csv
if grep -q "Bob" storage.csv; then
    echo "FAIL: Deleted contact Bob still present in storage.csv"
    exit 1
fi

# 2. Restart app to verify restoration from storage.csv and exit cleanly without saving (option 8)
OUTPUT=$(printf "8\n" | "$BIN_PATH")
echo "$OUTPUT" | grep -q "1 contact restored"

# 3. Verify non-numeric menu input does not cause an infinite loop
printf "abc\n8\n" | "$BIN_PATH" | grep -q "Invalid option"

echo "All CLI integration tests passed!"
