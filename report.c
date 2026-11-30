#include <stdio.h>

#include "report.h"
#include "user.h"



/* =========================================
   USER REPORTS
========================================= */

void userReports(int index)
{
    FILE* fp;

    int accountNumber;

    char name[50];

    double amount;

    double rate;

    int years;

    double emi;

    double maturity;

    int foundLoan = 0;

    int foundFD = 0;

    int foundTransaction = 0;



    /* =========================================
       CHECK USER VALIDITY
    ========================================= */

    if (index < 0 || index >= userCount) {

        printf("\nUser no longer exists!\n");
        return;
    } 



    printf("\n====================================");
    printf("\n           USER REPORTS");
    printf("\n====================================");



    /* =========================================
       ACCOUNT INFO
    ========================================= */

    printf("\nAccount Number : %d",
        users[index].accountNumber);

    printf("\nName           : %s",
        users[index].name);

    printf("\nBalance        : %.2lf",
        users[index].balance);

    printf("\nStatus         : %s",
        users[index].status == 1 ?
        "ACTIVE" : "FROZEN");



    /* =========================================
       LOAN REPORT
    ========================================= */

    printf("\n\n====================================");
    printf("\n            LOAN REPORT");
    printf("\n====================================\n");

    if (users[index].loanStatus == 1)
    {
        printf(
            "Active Loan : %.2lf\n",
            users[index].loanAmount
        );
    }
    else if (users[index].loanStatus == 0)
    {
        printf(
            "Loan Request Pending Approval\n"
        );
    }
    else
    {
        printf(
            "No active loan found.\n"
        );
    }

    /* =========================================
       FD REPORT
    ========================================= */

    printf("\n====================================");
    printf("\n             FD REPORT");
    printf("\n====================================\n");

    fp = fopen("fd.txt", "r");

    if (fp != NULL) {

        while (
            fscanf(
                fp,
                "%d|%49[^|]|%lf|%lf|%d|%lf\n",

                &accountNumber,
                name,
                &amount,
                &rate,
                &years,
                &maturity
            ) == 6
            ) {

            if (
                accountNumber ==
                users[index].accountNumber
                ) {

                printf(
                    "FD Amount       : %.2lf\n",
                    amount
                );

                printf(
                    "Interest Rate   : %.2lf%%\n",
                    rate
                );

                printf(
                    "Duration        : %d Years\n",
                    years
                );

                printf(
                    "Maturity Amount : %.2lf\n",
                    maturity
                );

                foundFD = 1;
            }
        }

        fclose(fp);
    }

    if (!foundFD) {

        printf("No FD records found.\n");
    }



    /* =========================================
       TRANSACTION REPORT
    ========================================= */

    printf("\n====================================");
    printf("\n       TRANSACTION HISTORY");
    printf("\n====================================\n");

    fp = fopen("transactions.txt", "r");

    if (fp != NULL) {

        int accNum;

        char type[50];

        double transAmount;

        double balance;

        while (
            fscanf(
                fp,
                "%d|%49[^|]|%lf|%lf\n",

                &accNum,
                type,
                &transAmount,
                &balance
            ) == 4
            ) {

            if (
                accNum ==
                users[index].accountNumber
                ) {

                printf(
                    "%-20s %-10.2lf %-10.2lf\n",

                    type,
                    transAmount,
                    balance
                );

                foundTransaction = 1;
            }
        }

        fclose(fp);
    }

    if (!foundTransaction) {

        printf("No transaction history found.\n");
    }
}



/* =========================================
   ADMIN REPORTS
========================================= */

void generateReports()
{
    int active = 0;
    int frozen = 0;

    float totalBalance = 0;
    float totalLoan = 0;
    float totalFD = 0;

    int highestIndex = 0;
    int lowestIndex = 0;

    if (userCount == 0)
    {
        printf("\n====================================");
        printf("\n         BANK REPORT");
        printf("\n====================================");

        printf("\nNo users available!\n");
        return;
    }

    for (int i = 0; i < userCount; i++)
    {
        totalBalance += users[i].balance;
        if (users[i].loanStatus == 1)
        {
            totalLoan += users[i].loanAmount;
        }
        totalFD += users[i].fdAmount;

        if (users[i].status)
            active++;
        else
            frozen++;

        if (users[i].balance >
            users[highestIndex].balance)
        {
            highestIndex = i;
        }

        if (users[i].balance <
            users[lowestIndex].balance)
        {
            lowestIndex = i;
        }
    }

    printf("\n====================================");
    printf("\n         BANK REPORT");
    printf("\n====================================");

    printf("\nTotal Users       : %d", userCount);

    printf("\nActive Users      : %d", active);

    printf("\nFrozen Users      : %d", frozen);

    printf("\nTotal Balance     : %.2f",
        totalBalance);

    printf("\nTotal Loans       : %.2f",
        totalLoan);

    printf("\nTotal FD Amount   : %.2f",
        totalFD);

    printf(
        "\nAverage Balance   : %.2f",
        totalBalance / userCount
    );

    printf(
        "\nHighest Balance   : %s (%.2f)",
        users[highestIndex].name,
        users[highestIndex].balance
    );

    printf(
        "\nLowest Balance    : %s (%.2f)\n",
        users[lowestIndex].name,
        users[lowestIndex].balance
    );
}