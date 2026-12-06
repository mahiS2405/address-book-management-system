#ifndef VALIDATE_H
#define VALIDATE_H
#include "contact.h"

/* Function declarations */
int validate_name(char []);
int validate_number(char []);
int validate_mail(char []);
int search(AddressBook *, char [], int );
void print_details(AddressBook *,int );
void moveback(AddressBook *,int );
int isunique(AddressBook *, char [], int );


#endif

