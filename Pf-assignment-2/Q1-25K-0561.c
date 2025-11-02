#include <stdio.h>

void add_new_book(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    int isbn;
    if (*count >= 100) {
        printf("Inventory full. Cannot add more books.\n");
        return;
    }
    printf("Enter ISBN (integer): ");
    if (scanf("%d", &isbn) != 1) {
        while (getchar() != '\n');
        printf("Invalid ISBN.\n");
        return;
    }
    for (int i = 0; i < *count; i++) {
        if (isbns[i] == isbn) {
            printf("Duplicate ISBN. Book not added.\n");
            return;
        }
    }
    isbns[*count] = isbn;
    printf("Enter title: ");
    scanf(" %[^\n]", titles[*count]);
    printf("Enter price: ");
    if (scanf("%f", &prices[*count]) != 1) {
        while (getchar() != '\n');
        printf("Invalid price.\n");
        return;
    }
    printf("Enter quantity: ");
    if (scanf("%d", &quantities[*count]) != 1) {
        while (getchar() != '\n');
        printf("Invalid quantity.\n");
        return;
    }
    (*count)++;
    printf("Book added successfully.\n");
}

void process_sale(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count == 0) {
        printf("No books in inventory.\n");
        return;
    }
    int isbn;
    printf("Enter ISBN to sell: ");
    if (scanf("%d", &isbn) != 1) {
        while (getchar() != '\n');
        printf("Invalid ISBN.\n");
        return;
    }
    int index = -1;
    for (int i = 0; i < *count; i++) {
        if (isbns[i] == isbn) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Book with ISBN %d not found.\n", isbn);
        return;
    }
    int copies;
    printf("Enter number of copies you want to sell: ");
    if (scanf("%d", &copies) != 1) {
        while (getchar() != '\n');
        printf("Invalid number.\n");
        return;
    }
    if (copies <= 0) {
        printf("Number of copies must be positive.\n");
        return;
    }
    if (quantities[index] < copies) {
        printf("Insufficient stock. Available: %d\n", quantities[index]);
        return;
    }
    quantities[index] -= copies;
    printf("Sale processed. Remaining quantity of \"%s\" (ISBN %d): %d\n", titles[index], isbns[index], quantities[index]);
}

void low_stock_report(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int found = 0;
    printf("Low-Stock Report (quantity < 5):\n");
    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            found = 1;
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n", isbns[i], titles[i], prices[i], quantities[i]);
        }
    }
    if (!found) {
        printf("No low-stock items.\n");
    }
}

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count = 0;
    int choice;

    do {
        printf("\nLiberty Books - Inventory Menu\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }
        switch (choice) {
            case 1:
                add_new_book(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                process_sale(isbns, titles, prices, quantities, &count);
                break;
            case 3:
                low_stock_report(isbns, titles, prices, quantities, count);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Enter 1-4.\n");
        }
    } while (choice != 4);

    return 0;
}
