#include "validate.h"
#include "contact.h"
#include<ctype.h>
#include<string.h>

int validate_name(char str[])
{   
    int i=0;
    if(str[0] == '\0')
    {
        printf("Invalid Name >> Name cannot be empty !\n");
        return 0;
    }
    while(str[i])
        {
            if(!isalpha((unsigned char)str[i]) && str[i]!=' ') // checks for spacial char and numbers are present or not, except space
            {
                printf("Invalid Name >> Name should contain alphabets only !\n");
                return 0;
            }
            i++;
        }
        return 1;
}

int validate_number(char str[])
{   
    int i=0;   
    while(str[i])
        {
            if(!isdigit((unsigned char)str[i]))        // checks for spacial char and alphabets
            {
                printf("Invalid Number >> Phone no. should contain digits only !\n");
                return 0;
            }
            i++;
        }
    if(strlen(str)!=10)       // checks string contains only 10 digits
    {
        printf("Invalid Number >> Enter 10 digit phone no. !\n");
        return 0;
    }
    return 1;
}

int validate_mail(char str[])
{   
    int i=0;
    char *com, *at;
    if(((com = strstr(str,".com")) == NULL) || ((at = strstr(str,"@")) == NULL)) // checks for 1st occurance of .com and @ in string,
        {                                                                                   // str>=at :checks char present before @ or not
            printf("Invalid email >> '@' or '.com' missing !\n"); //Ex. sdgsd.com , dsf@sdfdscom
            return 0;
        }
    if((strstr(com+4,".com") != NULL) || (strstr(at+1,"@") != NULL)) // checks 2nd occurance or .com and @ in string -> more than once means invalid
        {
            printf("Invalid email >> Multiple '@' or '.com' present !\n"); // Ex. abc@@gmail.com, abc@gmail.com.com
            return 0;
        }
    if(com == (at+1))   // checks domain present in between @ and .com : ex. @gmail.com ,@sdfs.com
        {
            printf("Invalid email >> Domain missing !\n");  //ex. abcd@.com ,xyz@.com
            return 0;
        }
    if(str>=at) // checks anything presnent before @ or not
        {
            printf("Invalid email >> Enter something before @ !\n"); // ex. @gmail.com 
            return 0;
        }
    while(str[i])
        {
            if(isalpha((unsigned char)str[i]) && isupper((unsigned char)str[i]))  //checks for uppercase letter present in string
            {
                printf("Invalid email >> Enter only Lower case charecter !\n"); //Ex. Abcd@gmail.com, abCD2@gmail.com
                return 0;
            }

            if(!isalnum((unsigned char)str[i]) && (str[i] != '@' && str[i] != '.')) // checks for spacial charecters except '@' and '.' in string
                {
                    printf("Invalid email >> Spacial char. are not allowed !\n"); // Ex. abc#@gmail.com, abcd12*@gmail.com
                    return 0;
                }
            i++;
        }
        return 1;            
}


// searching
int search(AddressBook *addressbook, char str[], int k)
{
    int i=0,count=0;
    switch(k)
        {
            case 1:
            {  
                while(i < addressbook->contact_count && count < 15)
                {
                    if(strstr(addressbook->contact_details[i].name,str)!=NULL)      //seaches str is present in name or not
                        search_arr[count++]=i;                                      //stores index of result into array
                    i++;
                }
                break;
            }
            case 2:
            {
                while(i < addressbook->contact_count && count < 15)
                {
                    if(strstr(addressbook->contact_details[i].number,str)!=NULL)    //searches str is present in number or not 
                        search_arr[count++]=i;
                    i++;
                }
                break;
            }
            case 3:
            {
                while(i < addressbook->contact_count && count < 15)
                {
                    if(strstr(addressbook->contact_details[i].mail,str)!=NULL)      // searches str is present in email or not 
                        search_arr[count++]=i;
                    i++;
                }
                break;
            }
            
        }
        return count;   //returns no. of result found
}


int isunique(AddressBook *addressbook, char str[], int k)
{
    int i=0;
    switch(k)
    {
        case 1: 
            {
                while(i < addressbook->contact_count)
                {
                    if(!strcmp(str,addressbook->contact_details[i].name))       //checks name is present in struct or not
                        {
                            printf("Not Unique!\n");
                            return 0;
                        }
                    i++;
                }
                return 1;
            }
        case 2: 
            {
                while(i < addressbook->contact_count)
                {
                    if(!strcmp(str,addressbook->contact_details[i].number))     //checks number is present in struct or not
                        {
                            printf("Not Unique!\n");
                            return 0;
                        }
                    i++;
                }
                return 1;
            }
        case 3: 
            {
                while(i < addressbook->contact_count)
                {
                    if(!strcmp(str,addressbook->contact_details[i].mail))   //checks email is present in struct or not
                        {
                            printf("Not Unique!\n");
                            return 0;
                        }
                    i++;
                }
                return 1;   //return 1 if not present in struct
            }
        default:
            return 0;
    }

}


// print details
void print_details(AddressBook *addressbook,int i)      //prints contact details of index [i]
{
        printf("%s\t",addressbook->contact_details[i].name);        
        printf("%s\t",addressbook->contact_details[i].number);
        printf("%s\n",addressbook->contact_details[i].mail);   
}

void moveback(AddressBook *addressbook,int i)
{
    while((i+1) < addressbook->contact_count)
    {
        addressbook->contact_details[i] = addressbook->contact_details[i+1];    //stores next index values in previous index 
        i++;
    }
    addressbook->contact_count--;
}

