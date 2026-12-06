/*
===============================================================================
                        Project 1: Address Book
===============================================================================

Title       : Address Book Management System

Description :
    Address Book is a console-based contact management application developed
    in C language. It allows users to store, manage, search, edit, delete,
    and display contact information efficiently. Contact details are stored
    permanently in a CSV file, enabling data restoration when the program
    is restarted.

Features :
    1. Add New Contact
       - Store contact name, mobile number, and email address.
       - Validates all user inputs before saving.

    2. Search Contact
       - Search contacts using:
            • Name
            • Mobile Number
            • Email Address

    3. Edit Contact
       - Modify existing contact details.
       - Supports updating name, number, and email.

    4. Delete Contact
       - Remove unwanted contacts from the address book.

    5. Display Contacts
       - View all stored contacts in a formatted table.

    6. Data Validation
       - Name accepts alphabets only.
       - Mobile number must contain exactly 10 digits.
       - Email format validation is performed.

    7. Duplicate Prevention
       - Prevents duplicate phone numbers and email addresses.

    8. File Handling
       - Contacts are saved in "storage.csv".
       - Automatically restores saved contacts when the program starts.

Start Date  : 13-6-2026
End Date    : 18-6-2026

Author  : Mahesh Sindam
===============================================================================
*/
#include "contact.h"

int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
   
    FILE *fp;
    if((fp = fopen("storage.csv","r")) == NULL) //opens storage.csv file in write+read mode if file is not present
    {
        fp = fopen("storage.csv","w+");
        if(fp == NULL)
        {
            perror("Error opening storage.csv");
            return 1;
        }
        fprintf(fp,"#%d\n",0);  //adds '#0' in file - means 0 contacts
        rewind(fp);
    }

    if(fscanf(fp,"#%d\n",&addressbook.contact_count) != 1 || addressbook.contact_count < 0)  //scans count data from file and stores into contact_count  
    {
        addressbook.contact_count = 0;
    }
    if(addressbook.contact_count > 100)
    {
        addressbook.contact_count = 100;
    }
    //Copy data from file into array stucture 

    int j=0;
    SET_COLOR(YELLOW);
    if(!addressbook.contact_count)
        printf(">>> you have 0 contacts to restore !!!");
    else
    {
        while(j<addressbook.contact_count)  //copies contact details from file into addresbook struct
        {
            if(fscanf(fp,"%19[^,], %10[^,], %19[^\n]\n",addressbook.contact_details[j].name,addressbook.contact_details[j].number,addressbook.contact_details[j].mail) != 3)
            {
                break;
            }
            j++;
        }
        addressbook.contact_count = j;
        printf(">>> %d contact restored !!!",addressbook.contact_count);
    }
    
    fclose(fp); // closes storage.csv file
    
    while(1) // infinite loop
    {
        SET_COLOR(RESET);
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Save & Exit\n8.Exit\n"); 
        SET_COLOR(YELLOW);
        printf("Enter the option >> ");
        SET_COLOR(MAGENTA);
        if(scanf("%d", &option) != 1)
        {
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
            option = 0;
        }
        SET_COLOR(BLUE);
        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            if(addressbook.contact_count)
                search_contacts(&addressbook);
            else
                printf(">>> You have 0 contacts to search!!!");
            break;
        }
        case 3:
        {
            if(addressbook.contact_count)
                edit_contact(&addressbook);
            else 
                printf(">>> You have 0 contacts !!!");
            break;
        }
            

        case 4:
        {
            //printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */
            if(addressbook.contact_count)
                delete_contact(&addressbook);
            else
                printf(">>> You have 0 contacts !!!");
            break;
        }
        case 5:
        {
            if(addressbook.contact_count)
                list_contacts(&addressbook);
            else    
                printf(">>> You have 0 contacts !!!");    
            break;
        }
         
        case 6:
            {
            save_contacts(&addressbook);
            if(!addressbook.contact_count)
            {
                SET_COLOR(BLUE);
                printf(">>> you have 0 contacts to save !!!");
                break;
            }
            SET_COLOR(GREEN);
            printf("contact saved\n");
            break;
            }

        case 7:
            save_contacts(&addressbook);
            SET_COLOR(GREEN);
            printf("contact saved\n");
            SET_COLOR(RESET);
            return 0;

        case 8:
            SET_COLOR(RESET);
            printf("Exit\n");
            return 0;

        default:
            SET_COLOR(RED);
            printf("Invalid option \n");
            break;
        }
    }
    return 0;
}
