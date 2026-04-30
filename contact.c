#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include<ctype.h>

int validName(char *s)    // Checks whether name contains only alphabets and spaces
{
    for (int i = 0; s[i]; i++)
        if (!isalpha(s[i]) && s[i] != ' ')
            return 0;
    return 1;
}

int validPhone(char *s)   // Checks whether phone number has exactly 10 digits and contains only numbers
{
    if (strlen(s) != 10) return 0;
    for (int i = 0; i < 10; i++)
        if (!isdigit(s[i])) return 0;
    return 1;
}

int validEmail(char *s) // Checks whether email is in lowercase and ends with @gmail.com
{
    if (!strstr(s, "@gmail.com")) return 0;
    for (int i = 0; s[i]; i++)
        if (!islower(s[i]) && !isdigit(s[i]) &&
            s[i] != '@' && s[i] != '.')
            return 0;
    return 1;
}

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria

    Contact temp;

    // -------- SORT CONTACTS ALPHABETICALLY (A-Z) --------
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = i + 1; j < addressBook->contactCount; j++)
        {
            // strcmp > 0 means name[i] comes AFTER name[j]
            if (strcmp(addressBook->contacts[i].name,
                       addressBook->contacts[j].name) > 0)
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    // -------- PRINT CONTACTS --------
    printf("\nName\t\tPhone\t\tEmail\n");
    printf("---------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-15s %-15s %s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    FILE *fp = fopen("contact.csv", "r");
    if (fp == NULL)
    {
        // First run only
        populateAddressBook(addressBook);
    }
    else
    {
        fclose(fp);
        loadContactsFromFile(addressBook);
    }
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    Contact newvalue;// Temporary structure used to store new contact details before saving
    

    while (1)// Loop keeps asking input until valid data is entered
{
    printf("Enter the name: ");
    scanf(" %[^\n]", newvalue.name);

    if(!validName(newvalue.name))// Calls validation function to check name correctness
    {
        printf("Name must contain only alphabets and spaces!\n");
        continue;


    }
    break;

    

    
  
}

    
     //PHONE1
    while(1)// Loop keeps asking input until valid data is entered
    {
    printf("Enter the phone number:");
    scanf("%s",newvalue.phone);

    if(!validPhone(newvalue.phone))
    {
        printf("Phone number must be exactly 10 digits!\n");
        continue;


    }
      int duplicate = 0;
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,newvalue.phone)== 0)
        {
        duplicate = 1;
            break;
           
        }
    }
    if (duplicate)// Prevents adding contact with existing phone number
    {
        printf("Phone number already exists!\n");
        continue;
    }
    break;
    }

   while (1)// Loop keeps asking input until valid data is entered
{
    printf("Enter the email: ");
    scanf("%s", newvalue.email);

    if(!validEmail(newvalue.email))
    {
        printf("Invalid email format!\n");
        continue;


    }
    // duplicate check
    int duplicate = 0;
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, newvalue.email) == 0)
        {
            duplicate = 1;
            break;
        }
    }

    if (duplicate)
    {
        printf("Email already exists!\n");
        continue;   // it will ask again
    }

    break;  //  valid email
}

    addressBook->contacts[addressBook->contactCount] = newvalue;  // Stores new contact at the next free index
    addressBook->contactCount++;  // Increments total number of contacts




    printf("<-------Contact created sucessfully------->\n");
    
    
}


void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

    int choice;
    char search[100];   // Stores user input for searching contact

    printf("Entere the choice(1-3):");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1 :
         printf("Enter the name :");
         scanf("%s", search);
         break;
         case 2 :
         printf("Enter the Phonenumber :");
         scanf("%s", search);
         break;
         case 3 :
         printf("Enter the email :");
         scanf("%s", search);
         break;
         default : 
         printf("Invalid! Enter the valid number(1-3)\n");
         return;
    }

    int flag = 0;// Used to track whether at least one contact is found
    int serialnumber = 1 ;
    for(int i = 0; i < addressBook -> contactCount; i++)
    {
     if(strstr(addressBook ->contacts[i].name, search) != NULL || strcmp(addressBook ->contacts[i].phone, search) == 0 || strcmp(addressBook ->contacts[i].email, search)== 0) // Performs partial string match to find name
     {
       if (flag == 0)
                printf("\n<----------- Contacts Found ---------->\n");

            flag = 1;

            printf("%d) Name  : %s\n", serialnumber, addressBook->contacts[i].name);
            printf("   Phone : %s\n", addressBook->contacts[i].phone);
            printf("   Email : %s\n\n", addressBook->contacts[i].email);

            serialnumber++;
        }
    }

    if (flag == 0)
        printf("\n<----------- Contact not found ---------->\n");
} 

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice;
    char search[100];

    printf("Entere the choice(1-3):");
    printf("1.Name\n2.Phone\n3.Email\n");
    scanf("%d", &choice);

    while (getchar() != '\n');

    switch(choice)
    {
        case 1 :
           printf("Enter the name :");
           scanf("%[^\n]", search);
           break;
        case 2 :
           printf("Enter the Phonenumber :");
           scanf("%s", search);
           break;
        case 3 :
           printf("Enter the email :");
           scanf("%s", search);
           break;
        default : 
           printf("Invalid! Enter the valid number(1-3)\n");
           return ;
    }

    int matchIndex[100];//store indexes of matched contacts
    int serialnumber = 0;
    

    for(int i = 0; i < addressBook -> contactCount; i++)
    {
     if(strstr(addressBook ->contacts[i].name, search) != NULL || strcmp(addressBook ->contacts[i].phone, search) == 0 || strcmp(addressBook ->contacts[i].email, search)== 0)
     {
        serialnumber++; // Serial number shown to user for selecting contact
        matchIndex[serialnumber] = i; // this is done to  display

        printf("%d) Name : %s\n",serialnumber,addressBook->contacts[i].name);
        printf("    Phone : %s\n",addressBook->contacts[i].phone);
        printf("    Email : %s\n",addressBook->contacts[i].email);
     }
    }
    if(serialnumber == 0)
    {
        printf("<--------No contact found------->\n");
        return;
    }
    int index;

    // -------- IF ONLY ONE MATCH --------
    if (serialnumber == 1)
    {
        index = matchIndex[1];
        printf("\nOnly one contact found. Editing it directly.\n");
    }
    else
    {
    
    //Now we should ask which serial number to edit so
    int choiceSno;
    printf("Enter Serial number you want to edit:");
    scanf("%d",&choiceSno);
    while (getchar() != '\n');// Clears the leftover newline character from input buffer after scanf to avoid skipping next input


    if(choiceSno < 1 || choiceSno > serialnumber)
    {
        printf("Invalid serial Number!\n");
        return;
    }
     index = matchIndex[choiceSno];

    }
        int option;
        char newvalue[100];

        printf("Enter what you want to edit:\n");
        printf("1. Name\n 2.Phone\n 3. Email\n");
        scanf(" %d", &option);

        

        switch(option)
        {
           case 1:
            while (1)
            {
                printf("Enter edited name: ");
                scanf(" %[^\n]", newvalue);

                if (!validName(newvalue))
                {
                    printf("Invalid name!\n");
                    continue;
                }
                strcpy(addressBook->contacts[index].name, newvalue);
                break;
            }
            break;

        case 2:
            while (1)
            {
                printf("Enter edited phone number: ");
                scanf("%s", newvalue);

                if (!validPhone(newvalue))
                {
                    printf("Invalid phone number!\n");
                    continue;
                }

                int duplicate = 0;
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].phone, newvalue) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("Phone number already exists!\n");
                    continue;
                }

                strcpy(addressBook->contacts[index].phone, newvalue);
                break;
            }
            break;

        case 3:
            while (1)
            {
                printf("Enter edited email: ");
                scanf("%s", newvalue);

                if (!validEmail(newvalue))
                {
                    printf("Invalid email!\n");
                    continue;
                }

                int duplicate = 0;
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (i != index &&
                        strcmp(addressBook->contacts[i].email, newvalue) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate)
                {
                    printf("Email already exists!\n");
                    continue;
                }

                strcpy(addressBook->contacts[index].email, newvalue);
                break;
            }
            break;

        default:
            printf("Invalid option!\n");
            return;
    }

    printf("<----- Contact updated successfully ----->\n");
     }

    



void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    char search[100];
    while (getchar() != '\n'); // Clears the leftover newline character from input buffer after scanf to avoid skipping next input



    printf("Enter name / phone / email you want to delete:");
    scanf("%[^\n]",search);

    int matchIndex[100];
    int serialnumber = 0;

    for(int i = 0; i < addressBook ->contactCount;i++)
    {
        if(strstr(addressBook ->contacts[i].name, search) != NULL || strcmp(addressBook ->contacts[i].phone, search) == 0 || strcmp(addressBook ->contacts[i].email, search)== 0)
        {
            serialnumber++;
            matchIndex[serialnumber] = i;
            printf("%d) Name  : %s\n", serialnumber, addressBook->contacts[i].name);
            printf("   Phone : %s\n", addressBook->contacts[i].phone);
            printf("   Email : %s\n\n", addressBook->contacts[i].email);
        }
    }

    if (serialnumber == 0)
    {
        printf("Contact not found!\n");
        return;
    }

    int index;

    
    if (serialnumber == 1)
    {
        index = matchIndex[1];
        printf("Only one contact found. Deleting it.\n");
    }
    else
    {
        int choiceSno;
        printf("Enter Serial number you want to delete: ");
        scanf("%d", &choiceSno);
        while (getchar() != '\n'); // Clears the leftover newline character from input buffer after scanf to avoid skipping next input

        if (choiceSno < 1 || choiceSno > serialnumber)
        {
            printf("Invalid serial number!\n");
            return;
        }

        index = matchIndex[choiceSno];
    }

    // -------- CONFIRM DELETE --------
    char ch;
    printf("Do you want to continue deleting? (Y/N): ");
    scanf(" %c", &ch);

    if (ch == 'Y' || ch == 'y')  // Confirms deletion based on user consent
    {
        for (int i = index; i < addressBook->contactCount - 1; i++) // Shifts contacts left to overwrite deleted contact
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;  // Decreases total contact count after deletion
        printf("Contact deleted successfully!\n");
    }
    else
    {
        printf("Delete cancelled.\n");
    }
}
