#include "contact.h"

//function for name validation
int validName(char str[])
{
    int i = 0;
    for(i = 0; str[i]; i++)
    {
        if(!isalpha(str[i]) && str[i] != ' ')
        {
            printf(RED"Name should contain only aplphabets\n"RESET);
            return 0;
        }
    }

    return 1;
}

//function for phone number validation
int validContact(char str[])
{
    
    int count = 0;
    if((str[0] >= '0' && str[0] <= '5') || strlen(str) != 10)
    {
        printf(RED"Number must start with 6 to 9\n"RESET);
        printf(RED"Number must be exactly 10 digits\n"RESET);
        return 0;
    }
    for( ; count < 10; count++)
    {
        if(!(isdigit(str[count])))
        {
            printf(RED"Number must contain digits only\n"RESET);
            return 0;
        }
    }
    return 1;
}

//function for mail validation
int validMail(char str[])
{
    if(str[0] == '@' || str[0] == '.')
    {
        printf(RED"Mail id should not start with @ or .\n"RESET);
        return 0;
    }
    int i = 0;
    char *ptr;
    
    while(str[i] != '\0' && str[i] != '@')
    {
        if(isdigit(str[i]) || islower(str[i]))
        {
            i++;
        }
        else if(str[i] == '.')
        {
            if(str[i + 1] == '.')
            {
                printf(RED"Mail id should not have consecutive dot(.)\n"RESET);
                return 0;
            }
            i++;
        } 
        else
        {
            printf(RED"Mail id should not contain special characters other than . and @\n"RESET);
            return 0;
        }
    }

    if(str[i] == '\0' || str[i + 1] == '.')
    {
        printf(RED"Mail id is not containing @ and .com \nor\n"RESET);
        printf(RED"Mail id should not have . after @\n"RESET);
        return 0;
    }

    ptr = strchr(str + i + 1, '@');

    if(ptr)
    {
        printf(RED"Mail id should only have one @\n"RESET);
        return 0;
    }

    ptr = strstr(str + i, ".com");

    if(!ptr || *(ptr + 4) != '\0')
    {
        printf(RED"Mail id should contain .com at last\n"RESET);
        return 0;
    }
    return 1;
}

//function for loading contacts
void initialize(AddressBook *addressBook)
{
    FILE *f1;
    f1 = fopen("contacts.txt", "r");
    if(f1 == NULL)
    {
        printf(RED"Initaliztion Unsuccessful\n"RESET);
        perror(RED"ERROR "RESET);
        return;
    }
    addressBook->contactCount = 0;
    char ch;
    ch = fgetc(f1);
    if(ch == EOF)
    {
        return;
    }
    int i = 0;
    rewind(f1);
    while(!feof(f1))
    {
        fscanf(f1, "%49[^,],%19[^,],%49[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        i++;
    }

    addressBook->contactCount = i;

    fclose(f1);
    return;
}

//function to display contacts 
void listContacts(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf(RED"                        ----No contacts to list----\n"RESET);
        printf(GREEN"Returning to main menu\n"RESET);
        return;
    }

    int i = 0;

    printf(YELLOW"\nTotal contacts : %d\n"RESET, addressBook->contactCount);
    printf(RED"\t\t\t\tContacts in the list\n"RESET);
    printf("+--------+---------------------------+--------------+--------------------------------+\n"
          "|"WHITE" %-7s"RESET "|" WHITE"  %-25s"RESET "|" WHITE"  %-12s"RESET "|" WHITE"  %-30s"RESET"|\n"
            "+--------+---------------------------+--------------+--------------------------------+\n"
                            , "Sl.No. ", "Name", "Phone No.", "Mail Id");
    for(i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-7d|  %-25s|  %-12s|  %-30s|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("+--------+---------------------------+--------------+--------------------------------+\n");
    }
    return;
}

//function to create new contact
void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == MAX_CONTACTS)
    {
        printf(RED"Address book is full, delete unwanted contacts to continue \nReturning to main menu\n"RESET);
        return;
    }
    printf("\n");
    int attempt = ATTEMPTS;
    char name[50] = {0}, con[20] = {0}, id[50] = {0};
    while(1)
    {
        if(attempt == 0)
        {
            printf(RED"No attempts left\n"RESET GREEN"Returning to main menu\n"RESET);
            return;
        }
        printf("Enter name : ");
        scanf(" %49[^\n]", name);
        attempt--;
        if(validName(name))
        {
            int flag = 0;
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasecmp(addressBook->contacts[i].name, name) == 0)
                {
                    flag = 1;
                    break;
                }
            }
            if(flag)
            {
                printf(RED"Entered name exist in address book\n%d attempt left\n"RESET, attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf(RED"%d attempt left\n"RESET, attempt);
        }

    }

    attempt = ATTEMPTS;
    while(1)
    {
        if(attempt == 0)
        {
            printf(RED"No attempts left\n"RESET GREEN"Returning to main menu\n"RESET);
            return;
        }
        printf("Enter phone number : ");
        scanf(" %19[^\n]", con);
        attempt--;
        if(validContact(con))
        {
            int flag = 0;
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasecmp(addressBook->contacts[i].phone, con) == 0)
                {
                    flag = 1;
                    break;
                }
            }
            if(flag)
            {
                printf(RED"Entered phone number exist in address book\n%d attempt left\n"RESET, attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf(RED"%d attempt left\n"RESET, attempt);
        }
    }

    attempt = ATTEMPTS;
    while(1)
    {
        if(attempt == 0)
        {
            printf(RED"No attempts left\n"RESET GREEN"Returning to main menu\n"RESET);
            return;
        }
        printf("Enter mail id : ");
        scanf(" %49[^\n]", id);
        attempt--;
        if(validMail(id))
        {
            int flag = 0;
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasecmp(addressBook->contacts[i].email, id) == 0)
                {
                    flag = 1;
                    break;
                }
            }
            if(flag)
            {
                printf(RED"Entered mail id exist in address book\n%d attempt left\n"RESET, attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf(RED"%d attempt left\n"RESET, attempt);
        }
    }
    
    
    strncpy(addressBook->contacts[addressBook->contactCount].name, name, strlen(name));
    strncpy(addressBook->contacts[addressBook->contactCount].phone, con, strlen(con));
    strncpy(addressBook->contacts[addressBook->contactCount].email, id, strlen(id));
    
    addressBook->contactCount++;
    printf(GREEN"New contact is added to the address book\nReturning to main menu\n"RESET);
}

//funtction to search a contact in book
int searchContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf(RED"                       ----No contacts to search----\n"RESET);
        printf(GREEN"Returning to main menu\n"RESET);
        return -1;
    }
    printf("\n");
    start_of_search :
    int choice, meta[MAX_CONTACTS], k = 0;
    do
    {
        printf("1. Search by name\n2. Search by phone number\n3. Search by mail id\n4. Return to main menu\n");
        printf(CYAN"Enter valid choice : "RESET);
        scanf("%d", &choice);
    } while ((choice < 1 || choice > 4) && printf(RED"\nInvalid choice, Try again...\n"RESET));
    
    if(choice == 1)
    {
        by_name :
        char name[50];
        int select, i;
        printf("Enter name to search : ");
        scanf(" %49[^\n]", name);

        k = 0;
        
        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].name, name) != NULL)
            {
                meta[k++] = i;
            }
        }
        search_name_again:
        printf(BLUE"\n                   Enter the serial number of the contact list  \n"RESET);
        printf("+--------+---------------------------+--------------+--------------------------------+\n"
              "|"WHITE" %-7s"RESET "|" WHITE"  %-25s"RESET "|" WHITE"  %-12s"RESET "|" WHITE"  %-30s"RESET"|\n"
            "+--------+---------------------------+--------------+--------------------------------+\n"
                            , "Sl.No. ", "Name", "Phone No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-25s|  %-12s|  %-30s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        if(k == 0)
        {
            printf("|"RED"                              ----Results not found----                             "RESET"|\n");
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\n" CYAN"Enter choice : "RESET, k + 1, k + 2, k + 3);                
        scanf("%d", &select);

        if(1 == (select - k))
        {
            goto by_name;
        }
         else if(2 == (select - k))
        {
            goto start_of_search;
        }
         else if(3 == (select - k))
        {
            printf(GREEN"Returning to main menu\n"RESET);
            return -1;                                   
        }
        else if(select > k + 3 || select < 1)
        {
            printf(RED"\nInvalid input\n"RESET CYAN"Enter valid choice : "RESET);
            goto search_name_again;
        }
        else if(select)
        {
            printf(BLUE"\n          Searched contact \n"RESET);
            printf("+--------------------------------------------+\n");
            printf("| Name       : %-30s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("+--------------------------------------------+\n");
            printf("| Phone no   : %-30s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("+--------------------------------------------+\n");
            printf("| Mail id    : %-30s|\n", addressBook->contacts[meta[select -1]].email);
            printf("+--------------------------------------------+\n");
            return meta[select - 1];
        }
    }

    else if(choice == 2)
    {
        by_contact :
        char cont[20];
        int select, i;
        printf("Enter contact number to search : ");
        scanf(" %19[^\n]", cont);

        k = 0;
        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].phone, cont) != NULL)
            {
                meta[k++] = i;
            }
        }
        search_contact_again:
        printf(BLUE"\n              Enter the serial number of the contact list  \n"RESET);                  
        printf("+--------+---------------------------+--------------+--------------------------------+\n"
              "|"BLUE" %-7s"RESET "|" BLUE"  %-25s"RESET "|" BLUE"  %-12s"RESET "|" BLUE"  %-30s"RESET"|\n"
            "+--------+---------------------------+--------------+--------------------------------+\n"
                            , "Sl.No. ", "Name", "Phone No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-25s|  %-12s|  %-30s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        if(k == 0)
        {
            printf("|"RED"                              ----Results not found----                             "RESET"|\n");
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\n"CYAN"Enter choice : "RESET, k + 1, k + 2, k + 3); 
        scanf("%d", &select);

        if(1 == (select - k))
        {
            goto by_contact;               
        }
        else if(2 == (select - k))
        {
            goto start_of_search;                    
        }
        else if(3 == (select - k))
        {
            printf(GREEN"Returning to main menu\n"RESET);
            return -1;
        }
        else if(select > k + 2 || select < 1)
        {
            printf(RED"\nInvalid input\n"RESET CYAN"Enter valid choice "RESET);
            goto search_contact_again;
        }
        else if(select)                                     
        {
            printf(BLUE"\n          Searched contact \n"RESET);
            printf("+--------------------------------------------+\n");
            printf("| Name       : %-30s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("+--------------------------------------------+\n");
            printf("| Phone no   : %-30s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("+--------------------------------------------+\n");
            printf("| Mail id    : %-30s|\n", addressBook->contacts[meta[select -1]].email);
            printf("+--------------------------------------------+\n");

             
        }
    }

    else if(choice == 3)
    {
        by_mail :
        char mail[50];
        int select, i;
        printf("Enter mail id to search : ");
        scanf(" %49[^\n]", mail);

        k = 0;
        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcasestr(addressBook->contacts[i].email, mail) != NULL)
            {
                meta[k++] = i;
            }
        }
        search_mail_again:
        printf(BLUE"\n                  Enter the serial number of the contact list  \n"RESET);
        printf("+--------+---------------------------+--------------+--------------------------------+\n"
               "|"BLUE" %-7s"RESET "|" BLUE"  %-25s"RESET "|" BLUE"  %-12s"RESET "|" BLUE"  %-30s"RESET"|\n"
            "+--------+---------------------------+--------------+--------------------------------+\n"
                            , "Sl.No. ", "Name", "Phone No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-25s|  %-12s|  %-30s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        if(k == 0)
        {
            printf("|"RED"                              ----Results not found----                             "RESET"|\n");
            printf("+--------+---------------------------+--------------+--------------------------------+\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\n"CYAN"Enter choice : "RESET, k + 1, k + 2, k + 3); 
        scanf("%d", &select);

        if(1 == (select - k))
        {
            goto by_mail;
        }
        else if(2 == (select - k))
        {
            goto start_of_search;
        }
        else if(3 == (select - k))
        {
            printf(GREEN"Returning to main menu\n"RESET);
            return -1;
        }
        else if(select > k + 3 || select < 1)
        {
            printf(RED"\nInvalid input\n"RESET CYAN"Enter valid choice : "RESET);
            goto search_mail_again;
        }
        else if(select )
        {
            printf(BLUE"\n          Searched contact \n"RESET);
            printf("+--------------------------------------------+\n");
            printf("| Name       : %-30s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("+--------------------------------------------+\n");
            printf("| Phone no   : %-30s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("+--------------------------------------------+\n");
            printf("| Mail id    : %-30s|\n", addressBook->contacts[meta[select -1]].email);
            printf("+--------------------------------------------+\n");
            return meta[select - 1];
        }
    }

    else if(choice == 4)
    {
        printf(GREEN"Returning to main menu\n"RESET);
        return -1;
    }

}

//function to edit the contact
void editContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf(RED"                  ----No contacts edit----\n"RESET);
        printf(GREEN"Returning to main menu\n"RESET);
        return;
    }
    search_again:
    printf("Search the contact to edit : \n");
    int editidx = -1;
    editidx = searchContact(addressBook);
    if(editidx == -1)
    {
        
        return;
    }
    char ch;
    confirm_edit:
    printf(CYAN"Confirm contact details to edit (y / n) : "RESET);
    scanf(" %c", &ch);
    if(ch == 'n' || ch == 'N')
    {
        select_choice_in_n:
        int choice;
        printf("\n1. Search again\n2. Return to main menu\n3. Exit\n"CYAN"Enter choice : "RESET);
        scanf("%d", &choice);
        if(choice == 1)
        {
            goto search_again;
        }
        else if(choice == 2)
        {
            return;
        }
        else if(choice == 3)
        {
            exit(0);
        }
        else
        {
            printf(RED"Invalid input\n"RESET);
            goto select_choice_in_n;
        }
    }
    else if(ch == 'Y' || ch == 'y')
    {
        int flag = 0;
        select_choice:
        int opt;
        printf("1. Edit name\n2. Edit phone number\n3. Edit mail id\n4. Return to main menu\n"CYAN"Enter the choice : "RESET);
        scanf("%d", &opt);

        if(opt == 1)
        {
            char name[50];
            int attempt = ATTEMPTS;
            while(1)
            {
                if(attempt == 0)
                {
                    printf(RED"No attempts left\n"RESET GREEN"Returning to previous menu\n"RESET);
                    goto select_choice;
                }
                printf("Enter new name : ");
                scanf(" %49[^\n]", name);
                attempt--;
                if(validName(name))
                {
                    int flag = 0;
                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcasecmp(addressBook->contacts[i].name, name) == 0)
                        {
                            flag = 1;
                            break;
                        }
                    }
                    if(flag)
                    {
                        printf(RED"Entered name exist in address book\nEnter different name\n%d attempt left\n"RESET, attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf(RED"%d attempt left\n"RESET, attempt);
                }
            
            }

            strncpy(addressBook->contacts[editidx].name, name, 49);
            flag = 1;
            printf(GREEN"----Name edit successful----\n\n"RESET);
            goto select_choice;
        }
        else if(opt == 2)
        {
            char con[20];
            int attempt = ATTEMPTS;
            while(1)
            {
                if(attempt == 0)
                {
                    printf(RED"No attempts left\n"RESET GREEN"Returning to previous menu\n"RESET);
                    goto select_choice;
                }
                printf("Enter phone no. : ");
                scanf(" %19[^\n]", con);
                attempt--;
                if(validContact(con))
                {
                    int flag = 0;
                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcasecmp(addressBook->contacts[i].phone, con) == 0)
                        {
                            flag = 1;
                            break;
                        }
                    }
                    if(flag)
                    {
                        printf(RED"Entered phone number exist in address book\nEnter different phone no.\n%d attempt left\n"RESET, attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf(RED"%d attempt left\n"RESET, attempt);
                }
            }

            strncpy(addressBook->contacts[editidx].phone, con, 19);
            flag = 1;
            printf(GREEN"----Phone no. edit successful----\n\n"RESET);
            goto select_choice;
        }
        else if(opt == 3)
        {
            char id[50];
            int attempt = ATTEMPTS;
            while(1)
            {
                if(attempt == 0)
                {
                    printf(RED"No attempts left\nReturning to previous menu\n"RESET);
                    goto select_choice;
                }
                printf("Enter mail id : ");
                scanf(" %49[^\n]", id);
                attempt--;
                if(validMail(id))
                {
                    int flag = 0;
                    for(int i = 0; i < addressBook->contactCount; i++)
                    {
                        if(strcasecmp(addressBook->contacts[i].email, id) == 0)
                        {
                            flag = 1;
                            break;
                        }
                    }
                    if(flag)
                    {
                        printf(RED"Entered mail id exist in address book\n%d attempt left\n"RESET, attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf(RED"%d attempt left\n"RESET, attempt);
                }
            }

            strncpy(addressBook->contacts[editidx].email, id, 49);
            flag = 1;
            printf(GREEN"----Mail id edit successful----\n\n"RESET);
            goto select_choice;
        }
        else if(opt == 4)
        {
            if(flag)
            {
                printf(GREEN"----Edit successful----\n"RESET);
            }
            printf(GREEN"Returning main menu...\n"RESET);
            return;
        }
        else
        {
            printf(RED"Invalid choice\n"RESET CYAN"Enter valid choice\n"RESET);
            goto select_choice;
        }

    }
    else
    {
        printf(RED"Invalid input\n"RESET"Try again...\n");
        goto confirm_edit;
    }
}

//function to delete contact
void deleteContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf(RED"                  ----No contacts delete----\n"RESET);
        printf(GREEN"Returning to main menu\n"RESET);
        return;
    }
    search_again:
    printf(BLUE"\nSearch the contact to delete : "RESET);
    int delIdx = -1;
    delIdx = searchContact(addressBook);
    if(delIdx == -1)
    {
        return;
    }
    char ch;
    confirm_delete:
    printf(CYAN"Confirm contact details to delete (y / n) : "RESET);
    scanf(" %c", &ch);
    if(ch == 'n' || ch == 'N')
    {
        select_choice:
        int choice;
        printf("\n1. Search again\n2. Exit\n"CYAN"Enter choice : "RESET);
        scanf("%d", &choice);
        if(choice == 1)
        {
            goto search_again;
        }
        else if(choice == 2)
        {
            exit(0);
        }
        else
        {
            printf(RED"Invalid input\n"RESET);
            goto select_choice;
        }
    }
    else if(ch == 'Y' || ch == 'y')
    {
        addressBook->contacts[delIdx] = addressBook->contacts[addressBook->contactCount - 1];
        memset(addressBook->contacts[addressBook->contactCount - 1].name, 0, strlen(addressBook->contacts[addressBook->contactCount - 1].name));
        memset(addressBook->contacts[addressBook->contactCount - 1].phone, 0, strlen(addressBook->contacts[addressBook->contactCount - 1].phone));
        memset(addressBook->contacts[addressBook->contactCount - 1].email, 0, strlen(addressBook->contacts[addressBook->contactCount - 1].email));
        
        addressBook->contactCount -= 1;
        printf(GREEN"     ----Delete successful----\n"RESET);
    }
    else
    {
        printf(RED"Invalid input\nTry again...\n"RESET);
        goto confirm_delete;
    }

}

//function to save updated contacts to file
void saveContactsToFile(AddressBook *AddressBook)
{
    FILE *fp;
    fp = fopen("contacts.txt", "w");
    
    if(fp == NULL)
    {
        perror(RED"ERROR "RESET);
        return;
    }
    
    for(int i = 0; i < AddressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", AddressBook->contacts[i].name, AddressBook->contacts[i].phone, AddressBook->contacts[i].email);
    }

    fclose(fp);
}

