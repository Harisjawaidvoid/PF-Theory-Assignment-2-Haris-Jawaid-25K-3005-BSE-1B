//Haris Jawaid 25K-3005 BSE-1B
//Question 5

#include <stdio.h>

void encodeText(char text[]) {
    int index = 0, size = 0;
    char reversed[5000], cipher[5000];
    int temp;

    while (text[index] != '\n' && text[index] != '\0') {
        size++;
        index++;
    }

    for (index = 0; index < size; index++) {
        reversed[index] = text[size - 1 - index];
        temp = reversed[index];
        cipher[index] = temp ^ 18;
    }
    cipher[size] = '\0';

    printf("\nEncoded message: %s\n\n", cipher);
}

void decodeText(char text[]) {
    int index = 0, size = 0;
    char reversed[5000], plain[5000];
    int temp;

    while (text[index] != '\n' && text[index] != '\0') {
        size++;
        index++;
    }

    for (index = 0; index < size; index++) {
        temp = text[size - 1 - index];
        plain[index] = temp ^ 18;
        reversed[index] = plain[index];
    }
    reversed[size] = '\0';

    printf("\nDecoded message: %s\n\n", reversed);
}

int main() {
    char msg[5000];
    int option = 0;

    while (option != 3) {
        printf("===== Message Encoder/Decoder =====\n");
        printf("1. Encode a message\n");
        printf("2. Decode a message\n");
        printf("3. Exit\n");
        printf("Select option: ");
        scanf("%d", &option);
        getchar(); // to clear newline from buffer

        switch (option) {
            case 1:
                printf("Enter text to encode: ");
                fgets(msg, 5000, stdin);
                encodeText(msg);
                break;

            case 2:
                printf("Enter text to decode: ");
                fgets(msg, 5000, stdin);
                decodeText(msg);
                break;

            case 3:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid selection. Try again.\n");
                break;
        }
    }

    return 0;
}

