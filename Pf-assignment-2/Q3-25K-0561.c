#include <stdio.h>

void modify_status(int area[101][101]) {
    int row, col, option, bit;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &row, &col);

    if(row < 1 || row > 100 || col < 1 || col > 100) {
        printf("Coordinates must be between 1 and 100.\n");
        return;
    }

    printf("Enter 1 to SET or 0 to CLEAR a flag: ");
    scanf("%d", &option);
    printf("Enter flag number (0 = Power, 1 = Overload, 2 = Maintenance): ");
    scanf("%d", &bit);

    if(bit < 0 || bit > 2) {
        printf("Invalid flag number.\n");
        return;
    }

    if(option == 1) {
        area[row][col] = area[row][col] | (1 << bit);
        printf("Flag %d set for sector (%d, %d)\n", bit, row, col);
    } else if(option == 0) {
        if(area[row][col] & (1 << bit)) {
            area[row][col] = area[row][col] & (~(1 << bit));
            printf("Flag %d cleared for sector (%d, %d)\n", bit, row, col);
        } else {
            printf("Flag %d is already cleared.\n", bit);
        }
    } else {
        printf("Invalid option.\n");
    }
}

void show_status(int row, int col, int area[101][101]) {
    if(row < 1 || row > 100 || col < 1 || col > 100) {
        printf("Coordinates must be between 1 and 100.\n");
        return;
    }

    printf("\n=== Sector (%d, %d) Report ===\n", row, col);
    printf("Power: %s\n", (area[row][col] & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (area[row][col] & 2) ? "YES" : "NO");
    printf("Maintenance: %s\n", (area[row][col] & 4) ? "Required" : "Not Required");
    printf("=============================\n");
}

int run_diagnostic(int area[101][101]) {
    int faulty = 0;
    for(int i = 1; i <= 100; i++) {
        for(int j = 1; j <= 100; j++) {
            if((area[i][j] & 2) || (area[i][j] & 4)) {
                faulty++;
            }
        }
    }
    return faulty;
}

int main() {
    int grid_area[101][101] = {0};
    int action;

    do {
        printf("\n--- IESCO Grid Monitoring System ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run Diagnostic\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &action);

        if(action == 1) {
            modify_status(grid_area);
        } else if(action == 2) {
            int r, c;
            printf("Enter coordinates to query (row col): ");
            scanf("%d %d", &r, &c);
            show_status(r, c, grid_area);
        } else if(action == 3) {
            int result = run_diagnostic(grid_area);
            printf("Total sectors with Overload or Maintenance issues: %d\n", result);
        } else if(action == 4) {
            printf("System shutting down.\n");
        } else {
            printf("Invalid choice. Try again.\n");
        }
    } while(action != 4);

    return 0;
}
