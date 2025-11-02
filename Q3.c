//Haris Jawaid 25K-3005 BSE-1B
//Question 3

#include <stdio.h>
#include <stdlib.h>

void modifySector(int map[3][3]);
void checkSector(int map[3][3]);
void runDiagnostics(int map[3][3]);
void showMenu();

int main() {
    int map[3][3] = {0};
    int option;

    while (1) {
        showMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                modifySector(map);
                break;
            case 2:
                checkSector(map);
                break;
            case 3:
                runDiagnostics(map);
                break;
            case 4:
                printf("\nShutting down monitoring console...\n");
                exit(0);
            default:
                printf("Invalid selection! Please try again.\n");
        }
    }

    return 0;
}

void showMenu() {
    printf("\n================ IESCO GRID CONTROL SYSTEM ================\n");
    printf("1. Update Sector Information\n");
    printf("2. View Sector Details\n");
    printf("3. Perform Full Diagnostics\n");
    printf("4. Exit Console\n");
    printf("============================================================\n");
    printf("Enter your choice: ");
}

void modifySector(int map[3][3]) {
    int row, col, flagChoice, action;

    printf("\nEnter sector position (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        printf("Coordinates out of range! Valid range is 0–2.\n");
        return;
    }

    printf("\nSelect a status flag to modify:\n");
    printf("1. Power Active\n");
    printf("2. Overload Alert\n");
    printf("3. Maintenance Needed\n");
    printf("Your choice: ");
    scanf("%d", &flagChoice);

    printf("Enter new state (1 = Enable, 0 = Disable): ");
    scanf("%d", &action);

    int flagMask;
    switch (flagChoice) {
        case 1: flagMask = 1; break;
        case 2: flagMask = 2; break;
        case 3: flagMask = 4; break;
        default:
            printf("Invalid flag selected.\n");
            return;
    }

    if (action == 1)
        map[row][col] |= flagMask;
    else
        map[row][col] &= ~flagMask;

    printf("Sector (%d, %d) has been successfully updated.\n", row, col);
}

void checkSector(int map[3][3]) {
    int row, col;

    printf("\nEnter sector position (row col): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        printf("Coordinates out of range!\n");
        return;
    }

    int val = map[row][col];

    printf("\n===== STATUS REPORT: Sector (%d, %d) =====\n", row, col);
    printf("Power Active: %s\n", (val & 1) ? "YES" : "NO");
    printf("Overload Alert: %s\n", (val & 2) ? "YES" : "NO");
    printf("Maintenance Needed: %s\n", (val & 4) ? "YES" : "NO");
    printf("Encoded Data Value: %d\n", val);
}

void runDiagnostics(int map[3][3]) {
    int row, col;
    int overloadTotal = 0, maintenanceTotal = 0;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            if (map[row][col] & 2)
                overloadTotal++;
            if (map[row][col] & 4)
                maintenanceTotal++;
        }
    }

    printf("\n******** GRID DIAGNOSTIC SUMMARY ********\n");
    printf("Overloaded Sectors Count: %d\n", overloadTotal);
    printf("Maintenance Required Count: %d\n", maintenanceTotal);
    printf("*****************************************\n");
}

