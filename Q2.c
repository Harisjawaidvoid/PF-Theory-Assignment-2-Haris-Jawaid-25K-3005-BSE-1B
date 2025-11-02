//Haris Jawaid 25K-3005 BSE-1B
//Question 2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int itemCode[10] = {110,111,112,113,114,115,116,117,118,119};
int stockQty[10] = {50, 10, 20, 8, 100, 3, 34, 21, 19, 2};
float unitPrice[10] = {100, 200, 300, 150, 12, 150, 100, 230, 130, 60};

char buyerName[10][50];
char buyerCNIC[10][20];
int buyerID[10];
int buyerCount = 0;
int currentBuyer = -1;

int basketCode[10];
int basketQty[10];
int basketCount = 0;
float grossTotal = 0;
float finalTotal = 0;
int discountApplied = 0;

void registerUser() {
    if (buyerCount >= 10) {
        printf("\nMaximum customer registration reached.\n");
        return;
    }

    getchar();
    printf("\nEnter Name: ");
    fgets(buyerName[buyerCount], sizeof(buyerName[buyerCount]), stdin);
    buyerName[buyerCount][strcspn(buyerName[buyerCount], "\n")] = '\0';

    printf("Enter CNIC: ");
    fgets(buyerCNIC[buyerCount], sizeof(buyerCNIC[buyerCount]), stdin);
    buyerCNIC[buyerCount][strcspn(buyerCNIC[buyerCount], "\n")] = '\0';

    buyerID[buyerCount] = 5000 + buyerCount;
    printf("Registration successful! Your Buyer ID: %d\n", buyerID[buyerCount]);

    currentBuyer = buyerCount;
    buyerCount++;
}

int findBuyer(int id) {
    int i;
    for (i = 0; i < buyerCount; i++) {
        if (buyerID[i] == id)
            return i;
    }
    return -1;
}

void verifyBuyer() {
    char opt;
    printf("\nAre you a registered buyer? (y/n): ");
    getchar();
    scanf("%c", &opt);

    if (opt == 'y' || opt == 'Y') {
        int id;
        printf("Enter your Buyer ID: ");
        scanf("%d", &id);
        int idx = findBuyer(id);

        if (idx != -1) {
            currentBuyer = idx;
            printf("\nWelcome back, %s!\n", buyerName[idx]);
        } else {
            printf("\nBuyer ID not found. Please register first.\n");
            registerUser();
        }
    } else {
        registerUser();
    }
}

void showInventory() {
    printf("\n================= STORE INVENTORY =================\n");
    printf("%-15s %-20s %-15s\n", "Item Code", "Available Stock", "Unit Price");
    printf("--------------------------------------------------\n");
    int i;
    for (i = 0; i < 10; i++) {
        printf("%-15d %-20d %-15.2f\n", itemCode[i], stockQty[i], unitPrice[i]);
    }
}

void updateStock(int code, int qty) {
    int i;
    for (i = 0; i < 10; i++) {
        if (itemCode[i] == code) {
            if (stockQty[i] >= qty) {
                stockQty[i] -= qty;
            } else {
                printf("\nInsufficient stock for this product.\n");
            }
            break;
        }
    }
}

void addToBasket() {
    int code, qty, i;
    showInventory();
    printf("\nEnter Item Code to purchase: ");
    scanf("%d", &code);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    for (i = 0; i < 10; i++) {
        if (itemCode[i] == code) {
            if (stockQty[i] >= qty) {
                basketCode[basketCount] = code;
                basketQty[basketCount] = qty;
                basketCount++;
                grossTotal += unitPrice[i] * qty;
                updateStock(code, qty);
                printf("\nAdded to basket successfully!\n");
            } else {
                printf("\nSorry, not enough stock available.\n");
            }
            return;
        }
    }

    printf("\nInvalid Item Code.\n");
}

void applyDiscount() {
    char ans, promo[20];
    printf("\nDo you have a discount code? (y/n): ");
    getchar();
    scanf("%c", &ans);

    if (ans == 'y' || ans == 'Y') {
        getchar();
        printf("Enter discount code: ");
        fgets(promo, sizeof(promo), stdin);
        promo[strcspn(promo, "\n")] = '\0';

        if (strcmp(promo, "Eid2025") == 0) {
            finalTotal = grossTotal * 0.75;
            discountApplied = 1;
            printf("\nPromo applied: 25%% OFF!\n");
        } else {
            printf("\nInvalid promo code.\n");
            finalTotal = grossTotal;
        }
    } else {
        finalTotal = grossTotal;
    }
}

void viewBill() {
    if (basketCount == 0) {
        printf("\nYour basket is empty. Add some items first.\n");
        return;
    }

    printf("\nGross Total: %.2f\n", grossTotal);
    applyDiscount();
    printf("Final Bill (after discount if any): %.2f\n", finalTotal);
}

void generateReceipt() {
    if (currentBuyer == -1) {
        printf("\nPlease register before generating a receipt.\n");
        return;
    }

    if (basketCount == 0) {
        printf("\nNo items in basket to show.\n");
        return;
    }

    printf("\n================ PURCHASE RECEIPT ================\n");
    printf("Buyer Name : %s\n", buyerName[currentBuyer]);
    printf("CNIC        : %s\n", buyerCNIC[currentBuyer]);
    printf("Buyer ID    : %d\n", buyerID[currentBuyer]);
    printf("--------------------------------------------------\n");
    printf("%-15s %-15s %-15s\n", "Item Code", "Quantity", "Price");
    printf("--------------------------------------------------\n");

    int i, j;
    for (i = 0; i < basketCount; i++) {
        int code = basketCode[i];
        for (j = 0; j < 10; j++) {
            if (itemCode[j] == code) {
                printf("%-15d %-15d %-15.2f\n", code, basketQty[i], unitPrice[j]);
            }
        }
    }

    printf("--------------------------------------------------\n");
    printf("Total (No Discount): %.2f\n", grossTotal);
    if (discountApplied)
        printf("Total (After 25%% Discount): %.2f\n", finalTotal);
    else
        printf("No discount was applied.\n");
    printf("==================================================\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n========== MINI MART BILLING SYSTEM ==========\n");
        printf("1. Register / Verify Buyer\n");
        printf("2. View Inventory\n");
        printf("3. Add Product to Basket\n");
        printf("4. View Bill\n");
        printf("5. Print Receipt\n");
        printf("6. Exit\n");
        printf("=============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                verifyBuyer();
                break;
            case 2:
                showInventory();
                break;
            case 3:
                if (currentBuyer == -1)
                    printf("\nPlease register or verify your ID first.\n");
                else
                    addToBasket();
                break;
            case 4:
                viewBill();
                break;
            case 5:
                generateReceipt();
                break;
            case 6:
                printf("\nThank you for shopping with us!\n");
                exit(0);
            default:
                printf("\nInvalid input. Try again.\n");
        }
    }
    return 0;
}

