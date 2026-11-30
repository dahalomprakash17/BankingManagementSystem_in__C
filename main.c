#include <stdio.h>
#include "user.h"
#include "filehandler.h"
#include "admin.h"
#include "atm.h"

void adminLogin();

int main() {

    int choice;
    char ch;

    loadUsersFromFile();

    do {
        printf("\n====================================");
        printf("\n    BANKING MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. User");
        printf("\n2. Admin");
        printf("\n3. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d%c", &choice,&ch) != 2 || ch != '\n') {
            printf("\nInvalid input!\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {

        case 1:
            userMenu();
            break;

        case 2:
            adminLogin();
            break;

        case 3:
            printf("\nThank you for using the system!\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}