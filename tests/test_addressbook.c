#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "contact.h"
#include "validate.h"

static void test_validate_name(void)
{
    assert(validate_name("Mahesh Sindam") == 1);
    assert(validate_name("Alice") == 1);
    assert(validate_name("") == 0);
    assert(validate_name("Alice123") == 0);
    assert(validate_name("Bob@Home") == 0);
}

static void test_validate_number(void)
{
    assert(validate_number("9876543210") == 1);
    assert(validate_number("123456789") == 0);
    assert(validate_number("12345678901") == 0);
    assert(validate_number("98765abc10") == 0);
}

static void test_validate_mail(void)
{
    assert(validate_mail("alice@gmail.com") == 1);
    assert(validate_mail("bob99@mail.com") == 1);
    assert(validate_mail("@gmail.com") == 0);
    assert(validate_mail("alice@.com") == 0);
    assert(validate_mail("alicegmail.com") == 0);
    assert(validate_mail("alice@gmail") == 0);
    assert(validate_mail("Alice@gmail.com") == 0);
    assert(validate_mail("alice#1@gmail.com") == 0);
    assert(validate_mail("a@@gmail.com") == 0);
    assert(validate_mail("a@b.com.com") == 0);
}

static void test_search_unique_and_delete(void)
{
    AddressBook book;
    book.contact_count = 2;

    strcpy(book.contact_details[0].name, "Alice");
    strcpy(book.contact_details[0].number, "9999999991");
    strcpy(book.contact_details[0].mail, "alice@test.com");

    strcpy(book.contact_details[1].name, "Bob");
    strcpy(book.contact_details[1].number, "9999999992");
    strcpy(book.contact_details[1].mail, "bob@test.com");

    assert(isunique(&book, "9999999991", 2) == 0);
    assert(isunique(&book, "9999999993", 2) == 1);
    assert(isunique(&book, "bob@test.com", 3) == 0);
    assert(isunique(&book, "carol@test.com", 3) == 1);

    assert(search(&book, "Ali", 1) == 1);
    assert(search_arr[0] == 0);
    assert(search(&book, "999999999", 2) == 2);
    assert(search(&book, "bob@", 3) == 1);
    assert(search_arr[0] == 1);

    moveback(&book, 0);
    assert(book.contact_count == 1);
    assert(strcmp(book.contact_details[0].name, "Bob") == 0);
}

int main(void)
{
    test_validate_name();
    test_validate_number();
    test_validate_mail();
    test_search_unique_and_delete();
    printf("\nAll unit tests passed!\n");
    return 0;
}
