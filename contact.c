#include "contact.h"

int validName(char str[])
{
    int i = 0;
    for(i = 0; str[i]; i++)
    {
        if(!isalpha(str[i]) && str[i] != ' ')
        {
            printf("Name should contain only aplphabets\n");
            return 0;
        }
    }

    return 1;
}

int validContact(char str[])
{
    
    int count = 0;
    if((str[0] >= '0' && str[0] <= '5') || strlen(str) != 10)
    {
        printf("Number must start with 6 to 9\n");
        printf("Number must be exactly 10 digits\n");
        return 0;
    }
    for( ; count < 10; count++)
    {
        if(!(isdigit(str[count])))
        {
            printf("Number must contain digits only\n");
            return 0;
        }
    }
    return 1;
}

int validMail(char str[])
{
    if(str[0] == '@' || str[0] == '.')
    {
        printf("Mail id should not start with @ or .\n");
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
                printf("Mail id should not have consecutive dot(.)\n");
                return 0;
            }
            i++;
        } 
        else
        {
            printf("Mail id should not contain special characters other than . and @\n");
            return 0;
        }
    }

    if(str[i] == '\0' || str[i + 1] == '.')
    {
        printf("Mail id should not have . after @\n");
        return 0;
    }

    ptr = strchr(str + i + 1, '@');

    if(ptr)
    {
        printf("Mail id should only have one @\n");
        return 0;
    }

    ptr = strstr(str + i, ".com");

    if(!ptr || *(ptr + 4) != '\0')
    {
        printf("Mail id should contain .com at last\n");
        return 0;
    }
    return 1;
}

void initialize(AddressBook *addressBook)
{
    FILE *f1;
    f1 = fopen("contacts.txt", "r");
    if(f1 == NULL)
    {
        printf("Initaliztion Unsuccessful\n");
        perror("ERROR ");
        return;
    }
    addressBook->contactCount = 0;
    int i = 0;
    while(!feof(f1))
    {
        fscanf(f1, "%49[^,],%19[^,],%49[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        i++;
    }

    addressBook->contactCount = i;

    fclose(f1);
    return;
}

void listContacts(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf("                  ----No contacts list----\n");
        printf("Returning to main menu\n");
        return;
    }

    int i = 0;

    printf("Total contacts : %d\n", addressBook->contactCount);
    printf("                         Contacts in the list\n");
    printf("--------------------------------------------------------------------------\n"
                                 "| %-7s|  %-20s|  %-15s|  %-20s|\n"
            "--------------------------------------------------------------------------\n"
                            , "Sl.No. ", "Name", "Mobile No.", "Mail Id");
    for(i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-7d|  %-20s|  %-15s|  %-20s|\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("--------------------------------------------------------------------------\n");
    }
    return;
}

void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount == MAX_CONTACTS)
    {
        printf("Address book is full, delete unwanted contacts to continue \nReturning to main menu\n");
        return;
    }
    printf("\n");
    int attempt = ATTEMPTS;
    char name[50] = {0}, con[20] = {0}, id[50] = {0};
    while(1)
    {
        if(attempt == 0)
        {
            printf("No attempts left\nReturning to main menu\n");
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
                printf("Entered name exist in address book\n%d attempt left\n", attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf("%d attempt left\n", attempt);
        }

    }

    attempt = ATTEMPTS;
    while(1)
    {
        if(attempt == 0)
        {
            printf("No attempts left\nReturning to main menu\n");
            return;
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
                printf("Entered phone no. exist in address book\n%d attempt left\n", attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf("%d attempt left\n", attempt);
        }
    }

    attempt = ATTEMPTS;
    while(1)
    {
        if(attempt == 0)
        {
            printf("No attempts left\nReturning to main menu\n");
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
                printf("Entered mail id exist in address book\n%d attempt left\n", attempt);
                continue;
            }
            else
            {
                break;
            }
        }
        else
        {
            printf("%d attempt left\n", attempt);
        }
    }
    
    
    strncpy(addressBook->contacts[addressBook->contactCount].name, name, strlen(name));
    strncpy(addressBook->contacts[addressBook->contactCount].phone, con, strlen(con));
    strncpy(addressBook->contacts[addressBook->contactCount].email, id, strlen(id));
    
    addressBook->contactCount++;
    printf("New contact is added to the address book\nReturning to main menu\n");
}

int searchContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf("                  ----No contacts to search----\n");
        printf("Returning to main menu\n");
        return -1;
    }
    printf("\n");
    start_of_search :
    int choice, meta[MAX_CONTACTS], k = 0;
    do
    {
        printf("1. Search by name\n2. Search by phone number\n3. Search by mail id\n4. Return to main menu\n");
        printf("Enter valid choice : ");
        scanf("%d", &choice);
    } while ((choice < 1 || choice > 4) && printf("\nInvalid input, Try again...\n"));
    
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
        printf("\n          Enter the serial number of the contact list  \n");
        printf("--------------------------------------------------------------------------\n"
                                 "| %-7s|  %-20s|  %-15s|  %-20s|\n"
            "--------------------------------------------------------------------------\n"
                            , "Sl.No. ", "Name", "Mobile No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-20s|  %-15s|  %-20s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("--------------------------------------------------------------------------\n");
        }
        if(k == 0)
        {
            printf("|                      ----Results not found----                         |\n");
            printf("--------------------------------------------------------------------------\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\nEnter choice : ", k + 1, k + 2, k + 3);                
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
            printf("Returning to main menu\n");
            return -1;                                  
        }
        else if(select > k + 2 || select < 1)
        {
            printf("\nInvalid input\nEnter valid choice : ");
            goto search_name_again;
        }
        else if(select)
        {
            printf("\n        Searched contact \n");
            printf("------------------------------------\n");
            printf("| Name       : %-20s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("------------------------------------\n");
            printf("| Phone no   : %-20s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("------------------------------------\n");
            printf("| Mail id    : %-20s|\n", addressBook->contacts[meta[select -1]].email);
            printf("------------------------------------\n");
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
        printf("\n          Enter the serial number of the contact list  \n");                  
        printf("--------------------------------------------------------------------------\n"
                                 "| %-7s|  %-20s|  %-15s|  %-20s|\n"
            "--------------------------------------------------------------------------\n"
                            , "Sl.No. ", "Name", "Mobile No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-20s|  %-15s|  %-20s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("--------------------------------------------------------------------------\n");
        }
        if(k == 0)
        {
            printf("|                      ----Results not found----                         |\n");
            printf("--------------------------------------------------------------------------\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\nEnter choice : ", k + 1, k + 2, k + 3); 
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
            printf("Returning to main menu\n");
            return -1;
        }
        else if(select > k + 2 || select < 1)
        {
            printf("\nInvalid input\nEnter valid choice ");
            goto search_contact_again;
        }
        else if(select)                                     
        {
            printf("\n        Searched contact \n");
            printf("------------------------------------\n");
            printf("| Name       : %-20s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("------------------------------------\n");
            printf("| Phone no   : %-20s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("------------------------------------\n");
            printf("| Mail id    : %-20s|\n", addressBook->contacts[meta[select -1]].email);
            printf("------------------------------------\n");

            return meta[select - 1];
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
        printf("\n          Enter the serial number of the contact list  \n");
        printf("--------------------------------------------------------------------------\n"
                                 "| %-7s|  %-20s|  %-15s|  %-20s|\n"
            "--------------------------------------------------------------------------\n"
                            , "Sl.No. ", "Name", "Mobile No.", "Mail Id");
        for(i = 0; i < k; i++)
        {
            printf("| %-7d|  %-20s|  %-15s|  %-20s|\n", i + 1, addressBook->contacts[meta[i]].name, addressBook->contacts[meta[i]].phone, addressBook->contacts[meta[i]].email);
            printf("--------------------------------------------------------------------------\n");
        }
        if(k == 0)
        {
            printf("|                      ----Results not found----                         |\n");
            printf("--------------------------------------------------------------------------\n");
        }
        printf("%3d. Modify search\n%3d. To previous menu \n%3d. To main menu\nEnter choice : ", k + 1, k + 2, k + 3); 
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
            printf("Returning to main menu\n");
            return -1;
        }
        else if(select > k + 2 || select < 1)
        {
            printf("\nInvalid input\nEnter valid choice : ");
            goto search_mail_again;
        }
        else if(select )
        {
            printf("\n        Searched contact \n");
            printf("------------------------------------\n");
            printf("| Name       : %-20s|\n", addressBook->contacts[meta[select - 1]].name);
            printf("------------------------------------\n");
            printf("| Phone no   : %-20s|\n", addressBook->contacts[meta[select - 1]].phone);
            printf("------------------------------------\n");
            printf("| Mail id    : %-20s|\n", addressBook->contacts[meta[select -1]].email);
            printf("------------------------------------\n");

            return meta[select - 1];
        }
    }

    else if(choice == 4)
    {
        printf("Returning to main menu\n");
        return -1;
    }

}

void editContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf("                  ----No contacts edit----\n");
        printf("Returning to main menu\n");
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
    printf("Confirm contact details to edit (y / n) : ");
    scanf(" %c", &ch);
    if(ch == 'n' || ch == 'N')
    {
        select_choice_in_n:
        int choice;
        printf("\n1. Search again\n2. Return to main menu\n3. Exit\nEnter choice : ");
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
            printf("Invalid input\n");
            goto select_choice_in_n;
        }
    }
    else if(ch == 'Y' || ch == 'y')
    {
        int flag = 0;
        select_choice:
        int opt;
        printf("1. Edit name\n2. Edit phone no.\n3. Edit mail id\n4. Return to main menu\nEnter the choice : ");
        scanf("%d", &opt);

        if(opt == 1)
        {
            char name[50];
            int attempt = ATTEMPTS;
            while(1)
            {
                if(attempt == 0)
                {
                    printf("No attempts left\nReturning to previous menu\n");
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
                        printf("Entered name exist in address book\nEnter different name\n%d attempt left\n", attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf("%d attempt left\n", attempt);
                }
            
            }

            strncpy(addressBook->contacts[editidx].name, name, strlen(addressBook->contacts[editidx].name));
            flag = 1;
            printf("----Name edit successful----\n\n");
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
                    printf("No attempts left\nReturning to previous menu\n");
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
                        printf("Entered phone no. exist in address book\nEnter different phone no.\n%d attempt left\n", attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf("%d attempt left\n", attempt);
                }
            }

            strncpy(addressBook->contacts[editidx].phone, con, strlen(addressBook->contacts[editidx].phone));
            flag = 1;
            printf("----Phone no. edit successful----\n\n");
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
                    printf("No attempts left\nReturning to previous menu\n");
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
                        printf("Entered mail id exist in address book\n%d attempt left\n", attempt);
                        continue;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    printf("%d attempt left\n", attempt);
                }
            }

            strncpy(addressBook->contacts[editidx].email, id, strlen(addressBook->contacts[editidx].email));
            flag = 1;
            printf("----Mail id edit successful----\n\n");
            goto select_choice;
        }
        else if(opt == 4)
        {
            if(flag)
            {
                printf("----Edit successful----\n");
            }
            printf("Returning main menu...\n");
            return;
        }
        else
        {
            printf("Invalid choice\nEnter valid choice\n");
            goto select_choice;
        }

    }
    else
    {
        printf("Invalid input\nTry again...\n");
        goto confirm_edit;
    }
}

void deleteContact(AddressBook *addressBook)
{
    if(addressBook->contactCount <= 0)
    {
        printf("                  ----No contacts delete----\n");
        printf("Returning to main menu\n");
        return;
    }
    search_again:
    printf("\nSearch the contact to delete : ");
    int delIdx = -1;
    delIdx = searchContact(addressBook);
    if(delIdx == -1)
    {
        return;
    }
    char ch;
    confirm_delete:
    printf("Confirm contact details to delete (y / n) : ");
    scanf(" %c", &ch);
    if(ch == 'n' || ch == 'N')
    {
        select_choice:
        int choice;
        printf("\n1. Search again\n2. Exit\nEnter choice : ");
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
            printf("Invalid input\n");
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
        printf("     ----Delete successful----\n");
    }
    else
    {
        printf("Invalid input\nTry again...\n");
        goto confirm_delete;
    }

}

void saveContactsToFile(AddressBook *AddressBook)
{
    FILE *fp;
    fp = fopen("contacts.txt", "w");
    
    if(fp == NULL)
    {
        perror("ERROR ");
        return;
    }

    for(int i = 0; i < AddressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n", AddressBook->contacts[i].name, AddressBook->contacts[i].phone, AddressBook->contacts[i].email);
    }

    fclose(fp);
}

