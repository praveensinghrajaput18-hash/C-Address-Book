#include "contact.h"

int main() {
    int choice = 0;
    AddressBook addressBook;
    initialize(&addressBook); 

    while(1)
    {
        printf(MAGENTA"\n==Address Book Menu==\n"RESET);
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf(YELLOW"Enter your choice: "RESET);
        scanf(" %d", &choice);
        while(getchar() != '\n');
    
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);               
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                listContacts(&addressBook);
                break;
            case 6:
                printf(GREEN"Saving and Exiting...\n"RESET);
                saveContactsToFile(&addressBook);
                exit(0);
                break;
            default:
                printf(RED"Invalid choice. Please try again.\n"RESET);
                break;
        }

        choice = 0;

    }
    
       return 0;
}
