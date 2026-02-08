#include <stdio.h>
#include <stdlib.h>

int main (int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <option1> <option2> ...\n", argv[0]);
        return 1;
    }

    printf("===== MENU =====\n");
    for (int i = 1; i < argc; i++) {
        printf("%d. %s\n", i, argv[i]);
    }

    int choice;
    printf("Enter your choice:  ");
    scanf("%d", &choice);

    if (choice < 1 || choice >= argc) {
        printf("Invalid choice!\n");
        return 1;
    }

    return choice;
}