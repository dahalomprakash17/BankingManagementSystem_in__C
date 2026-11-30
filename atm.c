#include <stdio.h>

#include "atm.h"
#include "user.h"
#include "transaction.h"
#include "filehandler.h"

void atmSimulation(int index)
{
    int choice;

    do {

        printf("\n====================================");
        printf("\n           ATM MACHINE");
        printf("\n====================================");

        printf("\n1. Check Balance");
        printf("\n2. Fast Cash");
        printf("\n3. Withdraw");
        printf("\n4. Deposit");
        printf("\n5. Statement");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("\nInvalid input!\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {

        case 1:
            printf("\n====================================");
            printf("\n       CHECK BALANCE");
            printf("\n====================================");
            printf(
                "\nCurrent Balance: %.2lf\n",
                users[index].balance
            );

            break;

        case 2:
            fastCash(index);
            break;

        case 3:
            withdrawMoney(index);
            break;

        case 4:
            deposit(index);
            break;

        case 5:
            miniStatement(index);
            break;

        case 6:
            printf("\nExiting ATM...\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 6);
}


/* =========================================
   FAST CASH
========================================= */

void fastCash(int index)
{
    int choice;

    double amount = 0;

    printf("\n====================================");
    printf("\n            FAST CASH");
    printf("\n====================================");

    printf("\n1. 500");
    printf("\n2. 1000");
    printf("\n3. 2000");
    printf("\n4. 5000");
    printf("\n5. Back");

    printf("\n\nEnter choice: ");

    if (scanf("%d", &choice) != 1) {

        printf("\nInvalid input!\n");
        clearInputBuffer();
        return;
    }

    switch (choice) {

    case 1:
        amount = 500;
        break;

    case 2:
        amount = 1000;
        break;

    case 3:
        amount = 2000;
        break;

    case 4:
        amount = 5000;
        break;

    case 5:
        return;

    default:
        printf("\nInvalid choice!\n");
        return;
    }

    if (amount > users[index].balance) {

        printf("\nInsufficient balance!\n");
        return;
    }

    users[index].balance -= amount;

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "ATM Withdraw",
        amount,
        users[index].balance
    );

    printf("\nPlease collect your cash.\n");

    printf(
        "Remaining Balance: %.2lf\n",
        users[index].balance
    );
}


/* =========================================
   MINI STATEMENT
========================================= */

void miniStatement(int index)
{
    FILE* fp;

    int accNum;

    char type[50];
    char date[50];

    double amount;
    double balance;

    int found = 0;

    struct Transaction
    {
        char type[50];
        char date[50];
        double amount;
    };

    struct Transaction lastFive[5];

    int count = 0;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo transaction history found!\n");
        return;
    }

    while (
        fscanf(
            fp,
            "%d|%49[^|]|%lf|%lf|%49[^\n]\n",
            &accNum,
            type,
            &amount,
            &balance,
            date
        ) == 5
        )
    {
        if (
            accNum ==
            users[index].accountNumber
            )
        {
            found = 1;

            if (count < 5)
            {
                strcpy(
                    lastFive[count].type,
                    type
                );

                strcpy(
                    lastFive[count].date,
                    date
                );

                lastFive[count].amount =
                    amount;

                count++;
            }
            else
            {
                for (int i = 0; i < 4; i++)
                {
                    lastFive[i] =
                        lastFive[i + 1];
                }

                strcpy(
                    lastFive[4].type,
                    type
                );

                strcpy(
                    lastFive[4].date,
                    date
                );

                lastFive[4].amount =
                    amount;
            }
        }
    }

    fclose(fp);

    printf("\n====================================");
    printf("\n           ATM RECEIPT");
    printf("\n====================================");

    printf(
        "\n\nAccount Number : %d",
        users[index].accountNumber
    );

    printf(
        "\nAvailable Balance : %.2lf",
        users[index].balance
    );

    printf("\n\n------------------------------------");
    printf("\n       LAST 5 TRANSACTIONS");
    printf("\n------------------------------------\n");

    if (!found)
    {
        printf(
            "No transactions found.\n"
        );
    }
    else
    {
        for (
            int i = count - 1;
            i >= 0;
            i--
            )
        {
            printf(
                "%-16s %-15s %.2lf\n",
                lastFive[i].date,
                lastFive[i].type,
                lastFive[i].amount
            );
        }
    }

    printf("\n------------------------------------");
    printf("\nThank You For Using Our ATM");
    printf("\n------------------------------------\n");
}