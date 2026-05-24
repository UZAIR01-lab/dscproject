#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LEN  50

typedef struct {
    int    id;
    char   name[NAME_LEN];
    int    quantity;
    float  price;
} Item;

Item inventory[MAX_ITEMS];
int  itemCount = 0;

/* ── helpers ── */
int findById(int id) {
    for (int i = 0; i < itemCount; i++)
        if (inventory[i].id == id) return i;
    return -1;
}

/* ── CRUD ── */
void addItem() {
    if (itemCount >= MAX_ITEMS) { puts("Inventory full!"); return; }
    Item it;
    printf("ID: ");       scanf("%d",  &it.id);
    if (findById(it.id) != -1) { puts("ID already exists."); return; }
    printf("Name: ");     scanf("%49s", it.name);
    printf("Quantity: "); scanf("%d",  &it.quantity);
    printf("Price: ");    scanf("%f",  &it.price);
    inventory[itemCount++] = it;
    puts("Item added.");
}

void displayAll() {
    if (!itemCount) { puts("No items in inventory."); return; }
    printf("\n%-6s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");
    puts("--------------------------------------------------");
    for (int i = 0; i < itemCount; i++)
        printf("%-6d %-20s %-10d $%-9.2f\n",
               inventory[i].id, inventory[i].name,
               inventory[i].quantity, inventory[i].price);
}

void searchItem() {
    int id; printf("Enter ID to search: "); scanf("%d", &id);
    int i = findById(id);
    if (i == -1) { puts("Item not found."); return; }
    printf("ID: %d | Name: %s | Qty: %d | Price: $%.2f\n",
           inventory[i].id, inventory[i].name,
           inventory[i].quantity, inventory[i].price);
}

void updateItem() {
    int id; printf("Enter ID to update: "); scanf("%d", &id);
    int i = findById(id);
    if (i == -1) { puts("Item not found."); return; }
    printf("New Name (current: %s): ",     inventory[i].name);
    scanf("%49s", inventory[i].name);
    printf("New Quantity (current: %d): ", inventory[i].quantity);
    scanf("%d", &inventory[i].quantity);
    printf("New Price (current: %.2f): ",  inventory[i].price);
    scanf("%f", &inventory[i].price);
    puts("Item updated.");
}

void deleteItem() {
    int id; printf("Enter ID to delete: "); scanf("%d", &id);
    int i = findById(id);
    if (i == -1) { puts("Item not found."); return; }
    inventory[i] = inventory[--itemCount];   /* swap with last */
    puts("Item deleted.");
}

void lowStockAlert() {
    int threshold; printf("Threshold: "); scanf("%d", &threshold);
    int found = 0;
    for (int i = 0; i < itemCount; i++)
        if (inventory[i].quantity <= threshold) {
            printf("LOW STOCK → ID: %d | %s | Qty: %d\n",
                   inventory[i].id, inventory[i].name, inventory[i].quantity);
            found = 1;
        }
    if (!found) puts("No items below threshold.");
}

/* ── main ── */
int main() {
    int choice;
    do {
        puts("\n=== Inventory Management ===");
        puts("1. Add Item");
        puts("2. Display All");
        puts("3. Search Item");
        puts("4. Update Item");
        puts("5. Delete Item");
        puts("6. Low Stock Alert");
        puts("0. Exit");
        printf("Choice: "); scanf("%d", &choice);

        switch (choice) {
            case 1: addItem();       break;
            case 2: displayAll();    break;
            case 3: searchItem();    break;
            case 4: updateItem();    break;
            case 5: deleteItem();    break;
            case 6: lowStockAlert(); break;
            case 0: puts("Bye!"); break;
            default: puts("Invalid choice.");
        }
    } while (choice != 0);

    return 0;
}