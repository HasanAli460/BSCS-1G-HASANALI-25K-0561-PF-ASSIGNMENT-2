#include <stdio.h>

#define MAXLEN 512

static void strip_newline(char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == '\n' || s[i] == '\r') { s[i] = '\0'; return; }
        i++;
    }
}

static int length(const char s[]) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

static void reverse_str(char s[]) {
    int n = length(s);
    for (int i = 0; i < n / 2; i++) {
        char t = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = t;
    }
}

void encodeMessage(char message[]) {
    reverse_str(message);
    for (int i = 0; message[i] != '\0'; i++) {
        unsigned char c = (unsigned char)message[i];
        c ^= (1u << 2);
        c ^= (1u << 5);
        message[i] = (char)c;
    }
}

void decodeMessage(char message[]) {
    for (int i = 0; message[i] != '\0'; i++) {
        unsigned char c = (unsigned char)message[i];
        c ^= (1u << 2);
        c ^= (1u << 5);
        message[i] = (char)c;
    }
    reverse_str(message);
}

int main(void) {
    char buffer[MAXLEN];
    int choice = 0;
    do {
        printf("\n1. Encode Message\n2. Decode Message\n3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input\n");
            continue;
        }
        while (getchar() != '\n');
        if (choice == 1) {
            printf("Enter message to encode:\n");
            if (!fgets(buffer, MAXLEN, stdin)) buffer[0] = '\0';
            strip_newline(buffer);
            encodeMessage(buffer);
            printf("Encoded message:\n%s\n", buffer);
        } else if (choice == 2) {
            printf("Enter message to decode:\n");
            if (!fgets(buffer, MAXLEN, stdin)) buffer[0] = '\0';
            strip_newline(buffer);
            decodeMessage(buffer);
            printf("Decoded message:\n%s\n", buffer);
        } else if (choice == 3) {
            printf("Exiting\n");
        } else {
            printf("Please enter 1, 2 or 3\n");
        }
    } while (choice != 3);
    return 0;
}
