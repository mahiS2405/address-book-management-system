#include "contact.h"
#include "validate.h"
int search_arr[15]; // Array for index storage

static void clear_input_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// Function Definitions
void create_contact(AddressBook *addressbook)
{  
    if (addressbook->contact_count >= 100)
    {
        SET_COLOR(RED);
        printf("Address book is full (max 100 contacts)!\n");
        return;
    }
    Contacts temp;
    char yn = 'n';
    SET_COLOR(RESET);
    printf("Adding new Contact!\n");
        valname:
        if (addressbook->contact_count >= 100)
        {
            SET_COLOR(RED);
            printf("Address book is full (max 100 contacts)!\n");
            return;
        }
        SET_COLOR(YELLOW);
        printf("Enter name : ");
        SET_COLOR(MAGENTA);
        if (scanf(" %19[^\n]",temp.name) != 1) { clear_input_line(); goto valname; }
        clear_input_line();
        if(!validate_name(temp.name)) goto valname; //validates name 
        valno:
        SET_COLOR(YELLOW);
        printf("Enter number : ");
        SET_COLOR(MAGENTA);
        if (scanf(" %10[^\n]",temp.number) != 1) { clear_input_line(); goto valno; }
        clear_input_line();
        if(!validate_number(temp.number) || !isunique(addressbook,temp.number,2)) goto valno; //validates number and checks unique or not 
        valmail:
        SET_COLOR(YELLOW);
        printf("Enter mail-id : ");
        SET_COLOR(MAGENTA);
        if (scanf(" %19[^\n]",temp.mail) != 1) { clear_input_line(); goto valmail; }
        clear_input_line();
        if(!validate_mail(temp.mail) || !isunique(addressbook,temp.mail,3)) goto valmail; //validates email and checks unique or not
    
    addressbook->contact_details[addressbook->contact_count++] = temp; // stores user input into array structure
    SET_COLOR(GREEN);
    printf(">> Contact added >>\n");
    SET_COLOR(YELLOW);
    printf("Add more Contacts ? [Y/N] :");
    SET_COLOR(MAGENTA);
    scanf(" %c",&yn);       // asks user input for exiting funtion
    if(yn=='N' || yn=='n')
        return;
    if(yn=='Y' || yn=='y')
        goto valname;
      
}

void list_contacts(AddressBook *addressbook)
{
    int i=0;
    SET_COLOR(CYAN);
    printf("--------------------------------------------\n");
    printf("Index\tName\tNumber\t\temail\n");
    printf("--------------------------------------------\n");

    while(i < addressbook->contact_count)           //prints contact details index-wise
    {
        printf("%d\t",i);
        print_details(addressbook,i++);             //prints contact details of [i]
    }

    printf("--------------------------------------------\n");
    SET_COLOR(BLUE);
    printf(">> Total contacts : %d>>\n",i);
    SET_COLOR(YELLOW);
    printf("Press anything to exit :"); // asks user input for exiting funtion
    // scanf(" %c",&yn);
    // if(yn)
    //     return;
    getchar();
    if(getchar())
        return;
        
}

void search_contacts(AddressBook *addressbook)
{
    int s = 0, i, rev;
    char yn = 'n';
    char str[20];
    again:
    i=0;
    SET_COLOR(RESET);
    printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\n"); /* Providing menu */
    SET_COLOR(YELLOW);
    printf("Enter the option : ");
    SET_COLOR(MAGENTA);
    if(scanf(" %d",&s) != 1)        //handles char input 
    {
        clear_input_line();
        s = 0;
    }
    if(s<1 || s>4) //validates input option (between 1 to 4 )
    {
        SET_COLOR(RED);
        printf("Invalid Input!\n");
        goto again;
    }
    if(s==4) return;
    SET_COLOR(YELLOW);
    printf("Enter search keyword : ");
    SET_COLOR(MAGENTA);
    scanf("%19s",str);
    rev=search(addressbook,str,s);      // searches keyword contains in any contact or not and returns no. of occurences
    if(!rev)
    {
        SET_COLOR(BLUE);
        printf("Not Found!!\n");
        goto exit;
    }
    i=0;
    SET_COLOR(CYAN);
    printf("--------------------------------------------\n");
    printf("Index\tName\tNumber\t\temail\n");
    printf("--------------------------------------------\n");
    while(i<rev)
    {
        printf("%d\t",i+1);
        print_details(addressbook,search_arr[i++]);     //prints contact details of [i] -- contacts which contains keyword
    }   
    printf("--------------------------------------------\n");
    SET_COLOR(BLUE);
    printf(">> %d Match found >>\n",i);
    exit:
    SET_COLOR(YELLOW);
    printf("Search again ? [Y/N] :");
    SET_COLOR(MAGENTA);
    scanf(" %c",&yn);   // asks user input for exiting funtion
    if(yn=='N' || yn=='n')
        return;
    if(yn=='Y' || yn=='y')
        goto again;
    //return;
}
void edit_contact(AddressBook *addressbook)
{
    int s = 0, i = 0, ind = 0, rev, target;
    char str[20], yn = 'n';
    again:
    SET_COLOR(RESET);
    printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : "); /* Providing menu */
    if(scanf(" %d",&s) != 1)
    {
        clear_input_line();
        s = 0;
    }
    if(s<1 || s>4)          //validates input option (between 1 to 4 )
    {
        printf("Invalid Input!\n");
        goto again;
    }
    if(s==4) return;
    printf("Enter search keyword : ");
    scanf("%19s",str);
    rev=search(addressbook,str,s);  // searches keyword contains in any contact or not and returns no. of occurences
    if(!rev)
    {
        printf("Not Found!!\n");            //prints contact details of [i] -- contacts which contains keyword 
        goto again;
    }
    i=0;
    printf("--------------------------------------------\n");
    printf("Index\tName\tNumber\t\temail\n");
    printf("--------------------------------------------\n");
    while(i<rev)
    {
        printf("%d\t",i+1);
        print_details(addressbook,search_arr[i++]);
    }
    printf("--------------------------------------------\n");    
    
    printf("Enter index no of contact to edit : ");     //user-input for index of selected contact
    if(scanf("%d",&ind) != 1 || ind < 1 || ind > rev)
    {
        clear_input_line();
        printf("Invalid index!\n");
        goto again;
    }
    target = search_arr[ind-1];
    print_details(addressbook,target);       // prints details of selected contact
    printf("What to Edit : \n1.Name \n2.Mobile number\n3.Mail ID\nEnter the option : "); /* Providing menu */
    if(scanf("%d",&s) != 1)
    {
        clear_input_line();
        s = 0;
    }
    
    switch(s)
    {
        case 1: {   //name
                    valname:
                    printf("Enter new name : ");
                    if(scanf(" %19[^\n]",str) != 1) { clear_input_line(); goto valname; }
                    clear_input_line();
                    if(!validate_name(str)) goto valname;           //validatates input
                    strcpy(addressbook->contact_details[target].name,str); //saves new value in array struct
                    break;
                }
        case 2: {   //mobile number
                    valno:
                    printf("Enter new number : ");
                    if(scanf(" %10[^\n]",str) != 1) { clear_input_line(); goto valno; }
                    clear_input_line();
                    if(!validate_number(str) || !isunique(addressbook,str,2)) goto valno; //validatates input
                    strcpy(addressbook->contact_details[target].number,str);     //saves new value in array struct
                    break;
                }
        case 3: {   //email
                    valmail:
                    printf("Enter new mail-id : ");
                    if(scanf(" %19[^\n]",str) != 1) { clear_input_line(); goto valmail; }
                    clear_input_line();
                    if(!validate_mail(str) || !isunique(addressbook,str,3)) goto valmail; //validatates input
                    strcpy(addressbook->contact_details[target].mail,str);       //saves new value in array struct
                    break;
                }
        default:
                printf("Invalid option!\n");
                goto again;
    }


    printf(">> Contact edited successfully >>\n");
    printf("Edit another contact ? [Y/N] :");   // asks user input for exiting funtion
    scanf(" %c",&yn);
    if(yn=='N' || yn=='n')
        return;
    if(yn=='Y' || yn=='y')
        goto again;
}

void delete_contact(AddressBook *addressbook)
{
    int s = 0, i = 0, ind = 0;
    int rev;
    char str[20], yn = 'n';
    again:
    printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : "); /* Providing menu */
    if(scanf(" %d",&s) != 1)
    {
        clear_input_line();
        s = 0;
    }
    if(s<1 || s>4)          //validates input option (between 1 to 4 )
    {
        printf("Invalid Input!\n");
        goto again;
    }
    if(s==4) return;
    printf("Enter search keyword : ");
    scanf("%19s",str);
    rev=search(addressbook,str,s);  // searches keyword contains in any contact or not and returns no. of occurences
    if(!rev)
    {
        printf("Not Found!!\n");
        goto again;
    }
    i=0;
    printf("--------------------------------------------\n");
    printf("Index\tName\tNumber\t\temail\n");
    printf("--------------------------------------------\n");
    while(i<rev)
    {
        printf("%d\t",i+1);
        print_details(addressbook,search_arr[i++]);     //prints contact details of [i] -- contacts which contains keyword
    }
    printf("--------------------------------------------\n");
        
    
    printf("Enter index no of contact to delete : ");     //user-input for index of selected contact
    if(scanf("%d",&ind) != 1 || ind < 1 || ind > rev)
    {
        clear_input_line();
        printf("Invalid index!\n");
        goto again;
    }
    print_details(addressbook,search_arr[ind-1]);        // prints details of selected contact
    printf("Are you sure you want to delete? [Y/N] :");     // asks for confirmation
    scanf(" %c",&yn);
    if(yn=='N' || yn=='n')
        goto exit;
    if(yn=='Y' || yn=='y')
    {
        moveback(addressbook,search_arr[ind-1]);        //deletes selected contact and moves contacts with -1 position
        printf(">> Contact Deleted  >>\n");
    }
    exit:
    printf("Delete more contact ? [Y/N] :");    // asks user input for exiting funtion
    scanf(" %c",&yn);
    if(yn=='N' || yn=='n')
        return;
    if(yn=='Y' || yn=='y')
        goto again;
}

void save_contacts(AddressBook *addressbook)
{
    FILE *fps = fopen("storage.csv", "w"); // opens storage.csv in w mode - overwrites with current contacts
    if (fps == NULL)
    {
        SET_COLOR(RED);
        perror("Error saving storage.csv");
        return;
    }
    fprintf(fps, "#%d\n", addressbook->contact_count); // adds contact_count in 1st line - ex. #2
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fprintf(fps, "%s, %s, %s\n",
                addressbook->contact_details[i].name,
                addressbook->contact_details[i].number,
                addressbook->contact_details[i].mail);
    }
    fclose(fps);
}



