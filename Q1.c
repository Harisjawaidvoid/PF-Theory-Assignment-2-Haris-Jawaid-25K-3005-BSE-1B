//Haris Jawaid BSE-1B 25K-3005
//Question 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char bookNames[100][50] = {
    "Pirates of the Caribbean",
    "Kill Bill Vol. 2",
    "1984",
    "John Wick",
    "Fifty Shades of Gray",
    "Around the World",
    "Jurassic World",
    "The Hobbit",
    "Thor: Love and Thunder",
    "Mission Impossible"
};

int bookCode[100]   = {1001, 2222, 3333, 4444, 5555, 6666, 7777, 8888, 9999, 1010};
int bookStock[100]  = {10, 5, 8, 3, 12, 6, 9, 7, 14, 15};
float bookPrice[100] = {499.99f, 299.50f, 199.75f, 250.00f, 150.25f, 320.00f, 275.50f, 400.75f, 600.00f, 350.40f};
int indexArr[100]   = {1,2,3,4,5,6,7,8,9,10};

float totalBill = 0.0f;

void cls(void) {
    system("cls");
}

void hold(void) {
    int c;
    printf("\nPress ENTER to continue...");
    while ((c = getchar()) != '\n' && c != EOF) {}
    getchar();
}

int findEmptySlot(void) {
    int i;
    for (i = 0; i < 100; i++) {
        if (indexArr[i] == 0)
            return i;
    }
    return -1;
}

void addBook(void) {
    int pos = findEmptySlot();
    if (pos == -1) {
        printf("No empty slot available!\n");
        hold();
        cls();
        return;
    }

    int code;
    printf("Add New Book\nEnter ISBN: ");
    if (scanf("%d", &code) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        hold();
        cls();
        return;
    }

    int i;
    for (i = 0; i < 100; i++) {
        if (bookCode[i] == code && indexArr[i] != 0) {
            printf("ISBN already exists for: %s\n", bookNames[i]);
            hold();
            cls();
            return;
        }
    }

    while (getchar() != '\n') {}

    printf("Enter Book Title: ");
    if (fgets(bookNames[pos], sizeof(bookNames[pos]), stdin) == NULL)
        bookNames[pos][0] = '\0';
    else
        bookNames[pos][strcspn(bookNames[pos], "\n")] = '\0';

    printf("Enter Price: ");
    if (scanf("%f", &bookPrice[pos]) != 1) {
        printf("Invalid input for price.\n");
        while (getchar() != '\n') {}
        hold();
        cls();
        return;
    }

    printf("Enter Stock Quantity: ");
    if (scanf("%d", &bookStock[pos]) != 1) {
        printf("Invalid input for stock.\n");
        while (getchar() != '\n') {}
        hold();
        cls();
        return;
    }

    bookCode[pos] = code;
    indexArr[pos] = pos + 1;

    printf("Book added successfully at position %d!\n", pos);
    hold();
    cls();
}

void sellBook(void) {
    int code, qty, found = 0;

    printf("Process Sale\nEnter Book ISBN: ");
    if (scanf("%d", &code) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        hold();
        cls();
        return;
    }

    int i;
    for (i = 0; i < 100; i++) {
        if (indexArr[i] != 0 && bookCode[i] == code) {
            found = 1;
            printf("Book: %s\n", bookNames[i]);
            printf("Enter Quantity: ");
            if (scanf("%d", &qty) != 1 || qty <= 0) {
                printf("Invalid quantity.\n");
                while (getchar() != '\n') {}
                break;
            }

            if (bookStock[i] < qty) {
                printf("Not enough stock available.\n");
            } else {
                bookStock[i] -= qty;
                totalBill += bookPrice[i] * qty;
                printf("Sale successful!\nCurrent total: %.2f\n", totalBill);
            }
            break;
        }
    }

    if (!found)
        printf("Book not found for ISBN %d\n", code);

    hold();
    cls();
}

void showLowStock(void) {
    int any = 0;
    printf("Low Stock Report (less than 5 items)\n");

    int i;
    for (i = 0; i < 100; i++) {
        if (indexArr[i] != 0 && bookStock[i] < 5) {
            any = 1;
            printf("\nTitle: %s\nISBN: %d\nRemaining: %d\n", bookNames[i], bookCode[i], bookStock[i]);
        }
    }

    if (!any)
        printf("\nAll books have sufficient stock.\n");

    hold();
    cls();
}

void displayBooks(void) {
    int i;
    printf("%-5s %-30s %-10s %-10s %-10s\n", "IX", "Book Name", "ISBN", "Stock", "Price");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < 100; i++) {
        if (indexArr[i] != 0) {
            printf("%-5d %-30s %-10d %-10d %-10.2f\n", indexArr[i], bookNames[i], bookCode[i], bookStock[i], bookPrice[i]);
        }
    }

    hold();
    cls();
}

void modifyBook(void) {
    int mode;
    printf("Modify Book Record\n");
    printf("Use ISBN (0) or Index (1): ");
    if (scanf("%d", &mode) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        hold();
        cls();
        return;
    }

    int i, code, option;
    if (mode == 0) {
        printf("Enter ISBN: ");
        if (scanf("%d", &code) != 1) {
            printf("Invalid ISBN.\n");
            while (getchar() != '\n') {}
            hold();
            cls();
            return;
        }

        for (i = 0; i < 100; i++) {
            if (indexArr[i] != 0 && bookCode[i] == code) {
                printf("1. Change Title\n2. Change ISBN\n3. Change Stock\n4. Change Price\n5. Clear Slot\nSelect: ");
                if (scanf("%d", &option) != 1) {
                    while (getchar() != '\n') {}
                    break;
                }
                while (getchar() != '\n') {}

                if (option == 1) {
                    printf("Enter new title: ");
                    fgets(bookNames[i], sizeof(bookNames[i]), stdin);
                    bookNames[i][strcspn(bookNames[i], "\n")] = '\0';
                } else if (option == 2) {
                    printf("Enter new ISBN: ");
                    scanf("%d", &bookCode[i]);
                } else if (option == 3) {
                    printf("Enter new stock: ");
                    scanf("%d", &bookStock[i]);
                } else if (option == 4) {
                    printf("Enter new price: ");
                    scanf("%f", &bookPrice[i]);
                } else if (option == 5) {
                    indexArr[i] = 0;
                    bookCode[i] = 0;
                    bookStock[i] = 0;
                    bookPrice[i] = 0.0f;
                    bookNames[i][0] = '\0';
                } else {
                    printf("Invalid choice.\n");
                }
                break;
            }
        }
    } else if (mode == 1) {
        printf("Enter Index Number: ");
        scanf("%d", &code);
        for (i = 0; i < 100; i++) {
            if (indexArr[i] == code) {
                printf("1. Change Title\n2. Change ISBN\n3. Change Stock\n4. Change Price\n5. Clear Slot\nSelect: ");
                if (scanf("%d", &option) != 1) break;
                while (getchar() != '\n') {}

                if (option == 1) {
                    printf("Enter new title: ");
                    fgets(bookNames[i], sizeof(bookNames[i]), stdin);
                    bookNames[i][strcspn(bookNames[i], "\n")] = '\0';
                } else if (option == 2) {
                    printf("Enter new ISBN: ");
                    scanf("%d", &bookCode[i]);
                } else if (option == 3) {
                    printf("Enter new stock: ");
                    scanf("%d", &bookStock[i]);
                } else if (option == 4) {
                    printf("Enter new price: ");
                    scanf("%f", &bookPrice[i]);
                } else if (option == 5) {
                    indexArr[i] = 0;
                    bookCode[i] = 0;
                    bookStock[i] = 0;
                    bookPrice[i] = 0.0f;
                    bookNames[i][0] = '\0';
                } else {
                    printf("Invalid choice.\n");
                }
                break;
            }
        }
    } else {
        printf("Invalid mode.\n");
    }

    hold();
    cls();
}

int main(void) {
    int i;
    for (i = 10; i < 100; i++) {
        indexArr[i] = 0;
        bookCode[i] = 0;
        bookStock[i] = 0;
        bookPrice[i] = 0.0f;
        bookNames[i][0] = '\0';
    }

    while (1) {
        int ch;
        printf("==== BOOKSTORE MANAGEMENT ====\n");
        printf("1. Add New Book\n");
        printf("2. Process Sale\n");
        printf("3. Low Stock Report\n");
        printf("4. Display Inventory\n");
        printf("5. Modify Inventory\n");
        printf("0. Exit\n");
        printf("==============================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n') {}
            continue;
        }

        switch (ch) {
            case 1: addBook(); break;
            case 2: sellBook(); break;
            case 3: showLowStock(); break;
            case 4: displayBooks(); break;
            case 5: modifyBook(); break;
            case 0:
                printf("Exiting system...\n");
                return 0;
            default:
                printf("Invalid option!\n");
                hold();
                cls();
        }
    }
}

