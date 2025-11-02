#include <stdio.h>

void push(int arr[], int *top, int limit) {
    if (*top >= limit - 1) {
        printf("Stack Overflow! No more space available.\n");
        return;
    }
    int val;
    printf("Enter a number to push: ");
    if (scanf("%d", &val) != 1) {
        while (getchar() != '\n');
        printf("Invalid input. Push cancelled.\n");
        return;
    }
    arr[++(*top)] = val;
    printf("%d added to the stack.\n", val);
}

void pop(int arr[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! Nothing to remove.\n");
        return;
    }
    printf("%d removed from the stack.\n", arr[(*top)--]);
}

void peek(int arr[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Top element: %d\n", arr[top]);
}

void display(int arr[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack (top -> bottom):\n");  // replaced arrow with ASCII
    for (int i = top; i >= 0; i--) {
        printf("%d\n", arr[i]);
    }
}

int read_int_safe() {
    int x;
    if (scanf("%d", &x) != 1) {
        while (getchar() != '\n');
        return 0x7fffffff; // invalid sentinel
    }
    return x;
}

int main() {
    int stack[100], top = -1, choice, limit;

    printf("Enter stack size (1 to 100): ");
    if (scanf("%d", &limit) != 1) {
        while (getchar() != '\n');
        printf("Invalid input. Using default size 10.\n");
        limit = 10;
    }
    if (limit < 1) limit = 1;
    if (limit > 100) limit = 100;

    do {
        printf("\n===== STACK MENU =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("======================\n");
        printf("Enter your choice: ");

        choice = read_int_safe();
        if (choice == 0x7fffffff) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                push(stack, &top, limit);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Program terminated.\n");
                break;
            default:
                printf("Invalid option! Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
