#include <stdio.h>
#include <string.h>
#include <time.h>

#include "transaction.h"
#include "user.h"
#include "filehandler.h"



/* =========================================
   SAVE TRANSACTION
========================================= */

void saveTransaction(
    int accountNumber,
    char type[],
    double amount,
    double balance
)
{
    FILE* fp;
    time_t now;
    struct tm* t;
    char date[20];

    fp = fopen("transactions.txt", "a");

    if (fp == NULL)
        return;

    time(&now);

    t = localtime(&now);

    strftime(
        date,
        sizeof(date),
        "%d-%m-%Y %H:%M:%S",
        t
    );

    fprintf(
        fp,
        "%d|%s|%.2lf|%.2lf|%s\n",
        accountNumber,
        type,
        amount,
        balance,
        date
    );

    fclose(fp);
}

/* =========================================
   DEPOSIT
========================================= */

void deposit(int index)
{
    double amount;

    printf("\n====================================");
    printf("\n            DEPOSIT");
    printf("\n====================================\n");

    do {

        printf("Enter amount to deposit: ");

        if (scanf("%lf", &amount) != 1) {

            printf("Invalid input!\n");
            clearInputBuffer();
            return;
        }

        if (amount <= 0) {

            printf("Amount must be greater than 0!\n");
        }

    } while (amount <= 0);

    users[index].balance += amount;

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "Deposit",
        amount,
        users[index].balance
    );

    printf("\nDeposit Successful!\n");

    printf(
        "New Balance: %.2lf\n",
        users[index].balance
    );
}



/* =========================================
   WITHDRAW
========================================= */

void withdrawMoney(int index)
{
    double amount;

    printf("\n====================================");
    printf("\n            WITHDRAW");
    printf("\n====================================\n");

    do {

        printf("Enter amount to withdraw: ");

        if (scanf("%lf", &amount) != 1) {

            printf("Invalid input!\n");
            clearInputBuffer();
            return;
        }

        if (amount <= 0) {

            printf("Amount must be greater than 0!\n");
        }

    } while (amount <= 0);

    if (amount > users[index].balance) {

        printf("\nInsufficient balance!\n");
        return;
    }

    users[index].balance -= amount;

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "Withdraw",
        amount,
        users[index].balance
    );

    printf("\nWithdrawal Successful!\n");

    printf(
        "Remaining Balance: %.2lf\n",
        users[index].balance
    );
}



/* =========================================
   MONEY TRANSFER
========================================= */

void moneyTransfer(int index)
{
    int receiverAcc;

    int receiverIndex = -1;

    double amount;

    printf("\n====================================");
    printf("\n         MONEY TRANSFER");
    printf("\n====================================\n");

    printf("Enter receiver account number: ");

    if (scanf("%d", &receiverAcc) != 1) {

        printf("Invalid account number!\n");
        clearInputBuffer();
        return;
    }

    if (
        receiverAcc ==
        users[index].accountNumber
        ) {

        printf(
            "\nCannot transfer to your own account!\n"
        );

        return;
    }

    for (int i = 0; i < userCount; i++) {

        if (
            users[i].accountNumber ==
            receiverAcc
            ) {

            receiverIndex = i;
            break;
        }
    }

    if (
        receiverIndex < 0 ||
        receiverIndex >= userCount
        ) {

        printf("\nReceiver account not found!\n");
        return;
    }

    printf("Enter transfer amount: ");

    if (scanf("%lf", &amount) != 1) {

        printf("Invalid amount!\n");
        clearInputBuffer();
        return;
    }

    if (amount <= 0) {

        printf("Amount must be greater than 0!\n");
        return;
    }

    if (amount > users[index].balance) {

        printf("\nInsufficient balance!\n");
        return;
    }

    users[index].balance -= amount;

    users[receiverIndex].balance += amount;

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "Transfer Sent",
        amount,
        users[index].balance
    );

    saveTransaction(
        users[receiverIndex].accountNumber,
        "Transfer Received",
        amount,
        users[receiverIndex].balance
    );

    printf("\nTransfer Successful!\n");
}



/* =========================================
   TRANSACTION HISTORY
========================================= */

void viewTransactionHistory(int index)
{
    FILE* fp = fopen("transactions.txt", "r");

    int accNum;

    char type[50];
    char date[50];

    double amount;
    double balance;

    int found = 0;

    if (fp == NULL) {

        printf(
            "\nNo transaction history found!\n"
        );

        return;
    }

    printf("\n====================================================");

    printf(
        "\n%-20s %-10s %-10s %-20s",
        "TYPE",
        "AMOUNT",
        "BALANCE",
        "DATE"
    );

    printf("\n====================================================\n");

    while (
        fscanf(
            fp,
            "%d|%49[^|]|%lf|%lf|%49[^\n]\n",

            &accNum,
            type,
            &amount,
            &balance,
            date
        ) == 5)
    {

        if (
            accNum ==
            users[index].accountNumber
            ) {

            printf(
                "%-20s %-10.2lf %-10.2lf %-20s\n",
                type,
                amount,
                balance,
                date
            );

            found = 1;
        }
    }

    if (!found) {

        printf("No transaction history found.\n");
    }

    fclose(fp);
}