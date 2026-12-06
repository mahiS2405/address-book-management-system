#ifndef CONTACT_H
#define CONTACT_H
#include <stdio.h>
#include<ctype.h>
#include<string.h>

// Structures for the Fields
typedef struct Contact_data
{
    char name[20];
    char number[11];
    char mail[20];

} Contacts;

// Structures foe the Contact deatils
typedef struct AddressBook_Data
{
    // Array of structures for the Fields sturucture
    Contacts contact_details[100];
    // To keep the track no of contact count
    int contact_count;
} AddressBook;


extern int search_arr[15]; // stores indexes of serched contact

// Define the raw ANSI codes
#define COLOR_RESET   "0"
#define COLOR_RED     "31"
#define COLOR_GREEN   "32"
#define COLOR_YELLOW  "33"
#define COLOR_BLUE    "34"
#define COLOR_MAGENTA "35"
#define COLOR_CYAN    "36"

// The macro function that injects the code into the ANSI sequence
#define SET_COLOR(code) printf("\033[%sm", COLOR_##code)


/* Function declarations */

void create_contact(AddressBook *);
void list_contacts(AddressBook *);
void search_contacts(AddressBook *);
void edit_contact(AddressBook *);
void delete_contact(AddressBook *);
void save_contacts(AddressBook *);

#endif
// CONTACT_H
