#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Lost & Found Item
struct Item {
    int itemID;
    char itemName[50];
    char personName[50];
    char status[10];   // Lost or Found
    char location[50];
};

// Function Prototypes
void addItem(struct Item *i);
void displayItem(struct Item i);
void saveToFile(struct Item i);
void loadFromFile();

int main() {

    int choice;
    struct Item i;

    while(1) {

        printf("\n===== Lost & Found Tracker System =====\n");
        printf("1. Add Item\n");
        printf("2. View Item Details\n");
        printf("3. Save Data\n");
        printf("4. Load Data\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                addItem(&i);
                break;

            case 2:
                displayItem(i);
                break;
                
            case 3:
                saveToFile(i);
                break;

            case 4:
                loadFromFile();
                break;

            case 5:
                printf("Exiting Program...\n");
                exit(0);

            default:
                printf("Invalid Choice! Try Again.\n");
        }
    }

    return 0;
}

// Function to Add Item
void addItem(struct Item *i) {

    printf("\nEnter Item ID: ");
    scanf("%d", &i->itemID);

    printf("Enter Item Name: ");
    scanf(" %[^\n]", i->itemName);

    printf("Enter Person Name: ");
    scanf(" %[^\n]", i->personName);

    printf("Enter Status (Lost/Found): ");
    scanf("%s", i->status);

    printf("Enter Location: ");
    scanf(" %[^\n]", i->location);

    printf("\nItem Added Successfully!\n");
}

// Function to Display Item Details
void displayItem(struct Item i) {

    printf("\n===== Item Details =====\n");

    printf("Item ID      : %d\n", i.itemID);
    printf("Item Name    : %s\n", i.itemName);
    printf("Person Name  : %s\n", i.personName);
    printf("Status       : %s\n", i.status);
    printf("Location     : %s\n", i.location);
}

// Function to Save Data into File
void saveToFile(struct Item i) {

    FILE *fp;

    fp = fopen("lostfound.txt", "w");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    fprintf(fp, "%d\n", i.itemID);
    fprintf(fp, "%s\n", i.itemName);
    fprintf(fp, "%s\n", i.personName);
    fprintf(fp, "%s\n", i.status);
    fprintf(fp, "%s\n", i.location);

    fclose(fp);

    printf("Data Saved Successfully!\n");
}

// Function to Load Data from File
void loadFromFile() {

    struct Item i;

    FILE *fp;

    fp = fopen("lostfound.txt", "r");

    if(fp == NULL) {
        printf("File Error!\n");
        return;
    }

    fscanf(fp, "%d\n", &i.itemID);
    fgets(i.itemName, sizeof(i.itemName), fp);
    fgets(i.personName, sizeof(i.personName), fp);
    fgets(i.status, sizeof(i.status), fp);
    fgets(i.location, sizeof(i.location), fp);

    // Remove newline character
    i.itemName[strcspn(i.itemName, "\n")] = 0;
    i.personName[strcspn(i.personName, "\n")] = 0;
    i.status[strcspn(i.status, "\n")] = 0;
    i.location[strcspn(i.location, "\n")] = 0;

    fclose(fp);

    printf("\n===== Loaded Data =====\n");

    displayItem(i);
}