#include <stdio.h>

void input_customer(char cname[], char cnic[]) {
    printf("\n--- Enter Customer Info ---\n");
    printf("Name: ");
    scanf(" %[^\n]", cname);
    printf("CNIC: ");
    scanf(" %[^\n]", cnic);
}

void show_stock(int codes[], int stock[], float cost[], int n) {
    int i;
    printf("\n--- Available Products ---\n");
    printf("Code\tQuantity\tPrice\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t\t%.2f\n", codes[i], stock[i], cost[i]);
    }
}

int find_product(int code[], int n, int item_code) {
    for (int i = 0; i < n; i++) {
        if (code[i] == item_code)
            return i;
    }
    return -1;
}

void add_item(int code[], int qty[], float price[], int n,
              int ccode[], int cqty[], float cprice[], int *cart_count) {
    int pcode, pqty, index;
    printf("\nEnter product code: ");
    scanf("%d", &pcode);
    index = find_product(code, n, pcode);
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }
    printf("Enter quantity: ");
    scanf("%d", &pqty);
    if (qty[index] < pqty) {
        printf("Not enough stock! Only %d left.\n", qty[index]);
        return;
    }
    qty[index] -= pqty;
    ccode[*cart_count] = code[index];
    cqty[*cart_count] = pqty;
    cprice[*cart_count] = price[index];
    (*cart_count)++;
    printf("Item added to cart!\n");
}

float compute_bill(int cqty[], float cprice[], int cart_count) {
    float total = 0;
    for (int i = 0; i < cart_count; i++) {
        total += cqty[i] * cprice[i];
    }
    return total;
}

void final_invoice(char cname[], char cnic[], float subtotal, float discount, float total) {
    printf("\n=========== INVOICE ===========\n");
    printf("Customer: %s\n", cname);
    printf("CNIC: %s\n", cnic);
    printf("Subtotal: %.2f\n", subtotal);
    printf("Discount: %.2f\n", discount);
    printf("Final Amount: %.2f\n", total);
    printf("================================\n");
}

int main() {
    int pcode[4] = {1, 2, 3, 4};
    int stock[4] = {10, 20, 15, 5};
    float price[4] = {100.0, 150.0, 200.0, 250.0};
    int n = 4;

    char cname[50], cnic[25];
    int info_entered = 0;

    int ccode[50], cqty[50];
    float cprice[50];
    int cart_count = 0;

    float subtotal = 0, discount = 0, total = 0;
    int choice;

    do {
        printf("\n---- Supermarket Menu ----\n");
        printf("1. Enter Customer Info\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Bill\n");
        printf("5. Print Invoice\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            input_customer(cname, cnic);
            info_entered = 1;
        } 
        else if (choice == 2) {
            show_stock(pcode, stock, price, n);
        } 
        else if (choice == 3) {
            add_item(pcode, stock, price, n, ccode, cqty, cprice, &cart_count);
        } 
        else if (choice == 4) {
            subtotal = compute_bill(cqty, cprice, cart_count);
            printf("Subtotal: %.2f\n", subtotal);
            int has_voucher;
            printf("Do you have a promo? (1=Yes / 0=No): ");
            scanf("%d", &has_voucher);
            if (has_voucher == 1) {
                char promo[20];
                printf("Enter code: ");
                scanf("%s", promo);
                int valid = 1;
                if (promo[0] == 'E' && promo[1] == 'i' && promo[2] == 'd') {
                    valid = 1;
                } else {
                    valid = 0;
                }
                if (valid) {
                    discount = subtotal * 0.25;
                    printf("Promo applied! 25%% off.\n");
                } else {
                    discount = 0;
                    printf("Invalid promo code.\n");
                }
            }
            total = subtotal - discount;
            printf("Final Total: %.2f\n", total);
        } 
        else if (choice == 5) {
            if (info_entered == 0)
                printf("Customer info not entered.\n");
            else
                final_invoice(cname, cnic, subtotal, discount, total);
        } 
        else if (choice == 6) {
            printf("Exiting program.\n");
        } 
        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
