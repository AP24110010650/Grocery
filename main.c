#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Grocery {
    char name[50];
    float price;
    float mrp;
    int batchNo;
    int expDay, expMonth, expYear;
    struct Grocery *next;
};

struct Grocery *head = NULL;

struct Grocery* createItem(char name[], float price, float mrp, int batchNo,
                           int day, int month, int year) {

    struct Grocery *newItem = (struct Grocery*)malloc(sizeof(struct Grocery));

    strcpy(newItem->name, name);
    newItem->price = price;
    newItem->mrp = mrp;
    newItem->batchNo = batchNo;
    newItem->expDay = day;
    newItem->expMonth = month;
    newItem->expYear = year;
    newItem->next = NULL;

    return newItem;
}

void addItem() {
    char name[50];
    float price, mrp;
    int batchNo, d, m, y;

    printf("Enter item name: ");
    scanf("%49s", name);

    printf("Enter selling price: ");
    scanf("%f", &price);

    printf("Enter MRP: ");
    scanf("%f", &mrp);

    printf("Enter Batch Number: ");
    scanf("%d", &batchNo);

    printf("Enter Expiry Date (DD MM YYYY): ");
    scanf("%d %d %d", &d, &m, &y);

    struct Grocery *newItem = createItem(name, price, mrp, batchNo, d, m, y);

    if (head == NULL)
        head = newItem;
    else {
        struct Grocery *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newItem;
    }

    printf("Item added successfully!\n");
}

void displayItems() {
    if (head == NULL) {
        printf("No items in the grocery list!\n");
        return;
    }

    struct Grocery *temp = head;

    printf("\n------------ GROCERY LIST ------------\n");
    while (temp != NULL) {
        printf("Name: %s | Price: %.2f | MRP: %.2f\n",
               temp->name, temp->price, temp->mrp);

        printf("Batch No: %d | Expiry: %02d/%02d/%04d\n",
               temp->batchNo, temp->expDay, temp->expMonth, temp->expYear);

        printf("--------------------------------------\n");
        temp = temp->next;
    }
}

void searchItem() {
    char searchName[50];
    printf("Enter item name to search: ");
    scanf("%49s", searchName);

    struct Grocery *temp = head;

    while (temp != NULL) {
        if (strcmp(temp->name, searchName) == 0) {

            printf("\nItem Found!\n");
            printf("Name: %s\nPrice: %.2f\nMRP: %.2f\nBatch No: %d\n",
                   temp->name, temp->price, temp->mrp, temp->batchNo);

            printf("Expiry Date: %02d/%02d/%04d\n",
                   temp->expDay, temp->expMonth, temp->expYear);

            return;
        }

        temp = temp->next;
    }

    printf("Item not found!\n");
}

void deleteItem() {
    char deleteName[50];
    printf("Enter item name to delete: ");
    scanf("%49s", deleteName);

    struct Grocery *temp = head;
    struct Grocery *prev = NULL;

    while (temp != NULL) {
        if (strcmp(temp->name, deleteName) == 0) {

            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            free(temp);

            printf("Item deleted successfully!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Item not found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Grocery Menu ---\n");
        printf("1. Add Item\n");
        printf("2. Display Items\n");
        printf("3. Search Item\n");
        printf("4. Delete Item\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addItem(); break;
            case 2: displayItems(); break;
            case 3: searchItem(); break;
            case 4: deleteItem(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
