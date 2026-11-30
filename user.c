#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "user.h"
#include "filehandler.h"
#include "transaction.h"
#include "calculator.h"
#include "atm.h"
#include "report.h"

struct User users[MAX_USERS];
int userCount = 0;




int isValidName(char name[])
{
    int i;

    for (i = 0; name[i] != '\0'; i++)
    {
        if (name[i] == ' ')
        {
            continue;
        }

        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
            (name[i] >= 'a' && name[i] <= 'z')))
        {
            return 0;
        }
    }

    return 1;
}

int isValidPhone(char phone[])
{
    int length = strlen(phone);

    if (length != 10)
    {
        return 0;
    }

    for (int i = 0; i < length; i++)
    {
        if (phone[i] < '0' ||
            phone[i] > '9')
        {
            return 0;
        }
    }

    return 1;
}

int phoneExists(char phone[])
{
    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].phone, phone) == 0)
        {
            return 1;
        }
    }

    return 0;
}

void userMenu() {
	int choice;
    char ch;
	do {
		printf("\n====================================");
		printf("\n           USER MENU");
		printf("\n====================================");
		printf("\n1. Login");
		printf("\n2. Register");
		printf("\n3. Back");

		printf("\n\nEnter your choice: ");

        if (scanf("%d%c", &choice,&ch) != 2 || ch!='\n') {
            printf("\nInvalid input!\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {

        case 1:
            userLogin();
            break;

        case 2:
            registerUser();
            break;

        case 3:
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 3);
}
void registerUser()
{
    if (userCount >= MAX_USERS)
    {
        printf("\nUser limit reached!\n");
        return;
    }

    printf("\n====================================");
    printf("\n         REGISTER ACCOUNT");
    printf("\n====================================\n");

    users[userCount].accountNumber =
        10001 + userCount;

 

    /* NAME VALIDATION */

    do
    {
        printf("Enter Full Name: ");

        fgets(
            users[userCount].name,
            sizeof(users[userCount].name),
            stdin
        );

        users[userCount].name[
            strcspn(
                users[userCount].name,
                "\n"
            )
        ] = '\0';

        if (strlen(users[userCount].name) == 0)
        {
            printf(
                "Name cannot be empty!\n"
            );
        }
        else if (
            !isValidName(
                users[userCount].name
            )
            )
        {
            printf(
                "Name can contain only alphabets and spaces!\n"
            );
        }

    } while (
        strlen(users[userCount].name) == 0 ||
        !isValidName(users[userCount].name)
        );



    /* AGE VALIDATION */

    do
    {
        printf("Enter Age: ");

        if (
            scanf(
                "%d",
                &users[userCount].age
            ) != 1
            )
        {
            printf("Invalid age!\n");

            clearInputBuffer();

            users[userCount].age = 0;

            continue;
        }

        if (
            users[userCount].age < 18 ||
            users[userCount].age > 120
            )
        {
            printf(
                "Age must be between "
                "18 and 120.\n"
            );
        }

    } while (
        users[userCount].age < 18
        );



    /* PIN VALIDATION */

    char pinStr[20] = "";

    do
    {
        printf("Enter 4-digit PIN: ");

        if (scanf("%19s", pinStr) != 1)
        {
            printf("Invalid input!\n");
            clearInputBuffer();
            continue;
        }

        if (strlen(pinStr) != 4)
        {
            printf("PIN must be exactly 4 digits!\n");
            continue;
        }

        int valid = 1;

        for (int i = 0; i < 4; i++)
        {
            if (pinStr[i] < '0' || pinStr[i] > '9')
            {
                valid = 0;
                break;
            }
        }

        if (!valid)
        {
            printf("PIN must contain digits only!\n");
            continue;
        }

        strcpy(users[userCount].pin, pinStr);

        break;

    } while (1);

    clearInputBuffer();

    



    /* PHONE VALIDATION */

    do
    {
        printf(
            "Enter Phone Number "
            "(10 digits): "
        );

        fgets(
            users[userCount].phone,
            sizeof(
                users[userCount].phone
                ),
            stdin
        );

        users[userCount].phone[
            strcspn(
                users[userCount].phone,
                "\n"
            )
        ] = '\0';

        if (
            !isValidPhone(
                users[userCount].phone
            )
            )
        {
            printf(
                "Phone number must "
                "contain exactly "
                "10 digits.\n"
            );

            continue;
        }

        if (
            phoneExists(
                users[userCount].phone
            )
            )
        {
            printf(
                "Phone number already "
                "registered.\n"
            );

            continue;
        }

        break;

    } while (1);



    /* ADDRESS VALIDATION */

    int validAddress;

    do
    {
        validAddress = 0;

        printf(
            "Enter Address: "
        );

        fgets(
            users[userCount].address,
            sizeof(
                users[userCount].address
                ),
            stdin
        );

        users[userCount].address[
            strcspn(
                users[userCount].address,
                "\n"
            )
        ] = '\0';

        for (
            int i = 0;
            users[userCount]
            .address[i] != '\0';
            i++
            )
        {
            if (
                users[userCount]
                .address[i] != ' '
                )
            {
                validAddress = 1;
                break;
            }
        }

        if (!validAddress)
        {
            printf(
                "Address cannot "
                "be empty!\n"
            );
        }

    } while (!validAddress);



    /* INITIAL VALUES */


    users[userCount].balance =
        INITIAL_DEPOSIT;

    users[userCount].status = 1;

    /* LOAN DETAILS */

    users[userCount].loanAmount = 0;
    users[userCount].loanStatus = -1;

    /* FD DETAILS */

    users[userCount].fdAmount = 0;



    /* SUCCESS MESSAGE */

    printf("\n====================================");
    printf("\n   ACCOUNT CREATED SUCCESSFULLY");
    printf("\n====================================");

    printf(
        "\nAccount Number : %d",
        users[userCount].accountNumber
    );

    printf(
        "\nName           : %s",
        users[userCount].name
    );

    printf(
        "\nAge            : %d",
        users[userCount].age
    );

    printf(
        "\nPhone          : %s",
        users[userCount].phone
    );

    printf(
        "\nOpening Balance: %.2f\n",
        users[userCount].balance
    );



    /* SAVE USER */

    userCount++;

    saveUsersToFile();
}


void userLogin() {

    int accountNumber;
    char pin[20];
    int attempts = 0;
    int found;

    do {
        found = 0;

        char ch;

        printf("\nEnter Account Number: ");

        if (scanf("%d%c", &accountNumber, &ch) != 2 || ch != '\n')
        {
            printf("Invalid account number!\n");
            clearInputBuffer();
            attempts++;
            continue;
        }

        printf("Enter PIN: ");

        if (scanf("%19s", pin) != 1)
        {
            printf("Invalid PIN input!\n");
            clearInputBuffer();
            attempts++;
            continue;
        }
        if (strlen(pin) != 4)
        {
            printf("PIN must be exactly 4 digits!\n");
            attempts++;
            continue;
        }

        for (int i = 0; i < userCount; i++) {

            if (
                users[i].accountNumber == accountNumber &&
                strcmp(users[i].pin, pin) == 0
                ) {

                found = 1;

                if (users[i].status == 0) {
                    printf("\nAccount is frozen!\n");
                    return;
                }

                printf("\nLogin Successful!\n");
                userDashboard(i);
                return;
            }
        }

        if (!found) {
            attempts++;
            printf("\nInvalid account or PIN!\n");
            printf("Attempts remaining: %d\n",
                MAX_TRIES - attempts);
        }

    } while (attempts < MAX_TRIES);

    printf("\nMaximum attempts exceeded!\n");
}
void userDashboard(int index) {

    int choice;

    do {
        printf("\n====================================");
        printf("\n        USER DASHBOARD");
        printf("\n====================================");
        printf("\nWelcome, %s",
            users[index].name);

        printf("\n\n1. Deposit");
        printf("\n2. Withdraw");
        printf("\n3. Transfer Money");
        printf("\n4. Transaction History");
        printf("\n5. Take Loan");
        printf("\n6. Repay Loan");
        printf("\n7. FD Calculator");
        printf("\n8. Withdraw FD");
        printf("\n9. ATM Simulation");
        printf("\n10. View Balance");
        printf("\n11. Reports");
        printf("\n12. Logout");
        printf("\n\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {

        case 1:
            deposit(index);
            break;

        case 2:
            withdrawMoney(index);
            break;

        case 3:
            moneyTransfer(index);
            break;

        case 4:
            viewTransactionHistory(index);
            break;

        case 5:
            loanCalculator(index);
            break;

        case 6:
            repayLoan(index);
            break;

        case 7:
            fdCalculator(index);
            break;

        case 8:
            withdrawFD(index);
            break;

        case 9:
            atmSimulation(index);
            break;

        case 10:
            printf("\n====================================");
            printf("\n         BALANCE CHECK");
            printf("\n====================================");
            printf("\nCurrent Balance: %.2f\n",
                users[index].balance);
            break;

        case 11:
            userReports(index);
            break;

        case 12:
            printf("\nLogging out...\n");
            break;

        default:
            printf("\nFeature coming soon.\n");
        }

    } while (choice != 12);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' &&
        c != EOF);
}

int readInteger(const char* prompt)
{
    char input[100];
    int value;
    char extra;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            return -1;
        }

        if (sscanf(input, "%d %c", &value, &extra) == 1)
        {
            return value;
        }

        printf("Invalid input! Please enter numbers only.\n");
    }
}

		


	