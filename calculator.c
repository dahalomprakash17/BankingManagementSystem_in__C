#include <stdio.h>
#include <math.h>
#include<errno.h>

#include "calculator.h"
#include "user.h"
#include "filehandler.h"
#include "transaction.h"



/* =========================================
   EMI CALCULATION
========================================= */

double calculateEMI(
    double principal,
    double annualRate,
    int months
)
{
    double monthlyRate;

    double emi;

    monthlyRate = annualRate / 12 / 100;

    emi =
        (
            principal *
            monthlyRate *
            pow(1 + monthlyRate, months)
            )
        /
        (
            pow(1 + monthlyRate, months) - 1
            );

    return emi;
}



/* =========================================
   FD CALCULATION
========================================= */

double calculateFD(
    double principal,
    double annualRate,
    int years
)
{
    double maturityAmount;

    maturityAmount =
        principal *
        pow(
            1 + annualRate / 100,
            years
        );

    return maturityAmount;
}



/* =========================================
   LOAN CALCULATOR
========================================= */

void loanCalculator(int index)
{
    double principal;
    double annualRate;
    double emi;

    int years;
    int months;

  

    /* =========================================
       LOAN ELIGIBILITY CHECKS
    ========================================= */

    /* =========================================
   LOAN STATUS CHECK
========================================= */

    if (users[index].loanStatus == 0)
    {
        printf("\n====================================");
        printf("\n         LOAN STATUS");
        printf("\n====================================");

        printf(
            "\nYour previous loan request is still pending.\n"
        );

        printf(
            "Please wait for admin approval.\n"
        );

        return;
    }

    if (users[index].loanStatus == 1)
    {
        printf("\n====================================");
        printf("\n         LOAN STATUS");
        printf("\n====================================");

        printf(
            "\nYou already have an active loan.\n"
        );

        printf(
            "Outstanding Loan: %.2lf\n",
            users[index].loanAmount
        );

        printf(
            "Please repay your current loan first.\n"
        );

        return;
    }

    if (users[index].age < 21)
    {
        printf(
            "\nMinimum age for loan is 21 years.\n"
        );

        return;
    }

    if (users[index].status == 0)
    {
        printf(
            "\nFrozen accounts cannot apply for loans.\n"
        );

        return;
    }

    if (users[index].balance < 5000)
    {
        printf(
            "\nMinimum balance of 5000 required.\n"
        );

        return;
    }

    printf("\n====================================");
    printf("\n         LOAN CALCULATOR");
    printf("\n====================================\n");

    printf("Enter Loan Amount: ");

    if (scanf("%lf", &principal) != 1 ||
        principal <= 0)
    {
        printf("\nInvalid amount!\n");

        clearInputBuffer();
        return;
    }

    /* =========================================
       MAXIMUM LOAN LIMIT
    ========================================= */

    double maxLoan =
        users[index].balance * 10;

    if (principal > maxLoan)
    {
        printf(
            "\nMaximum eligible loan is %.2lf\n",
            maxLoan
        );

        return;
    }

    printf("Enter Annual Interest Rate: ");

    if (scanf("%lf", &annualRate) != 1 ||
        annualRate <= 0)
    {
        printf("\nInvalid interest rate!\n");

        clearInputBuffer();
        return;
    }

    printf("Enter Loan Duration (Years): ");

    if (scanf("%d", &years) != 1 ||
        years <= 0)
    {
        printf("\nInvalid duration!\n");

        clearInputBuffer();
        return;
    }

    months = years * 12;

    emi = calculateEMI(
        principal,
        annualRate,
        months
    );

    /* =========================================
       SAVE LOAN TO USER
    ========================================= */

    users[index].loanAmount = principal;
    users[index].loanStatus = 0;   // Pending approval

    saveUsersToFile();

    

    /* =========================================
       SAVE TRANSACTION
    ========================================= */

    saveTransaction(
        users[index].accountNumber,
        "Loan Request",
        principal,
        users[index].balance
    );

    printf("\n====================================");
    printf("\n      LOAN REQUEST SUBMITTED");
    printf("\n====================================");

    printf(
        "\nRequested Amount : %.2lf",
        principal
    );

    printf(
        "\nInterest Rate    : %.2lf%%",
        annualRate
    );

    printf(
        "\nDuration         : %d Years",
        years
    );

    printf(
        "\nEstimated EMI    : %.2lf",
        emi
    );

    printf(
        "\n\nLoan request submitted."
    );

    printf(
        "\nWaiting for admin approval.\n"
    );
}

/* =========================================
   LOAN REPAY
========================================= */

void repayLoan(int index)
{
    double payment;

    if (users[index].loanStatus == 0)
    {
        printf("\nLoan has not been approved yet.\n");
        return;
    }

    if (users[index].loanStatus == 2)
    {
        printf("\nLoan request was rejected.\n");
        return;
    }

    if (users[index].loanStatus == -1)
    {
        printf("\nNo active loan found!\n");
        return;
    }

    if (users[index].loanStatus != 1)
    {
        printf("\nLoan is not active.\n");
        return;
    }

    printf(
        "\nOutstanding Loan: %.2f\n",
        users[index].loanAmount
    );

    printf("Enter payment amount: ");

    if (scanf("%lf", &payment) != 1)
    {
        clearInputBuffer();
        return;
    }

    if (payment <= 0)
    {
        printf("\nInvalid amount!\n");
        return;
    }

    if (payment > users[index].balance)
    {
        printf("\nInsufficient balance!\n");
        return;
    }

    users[index].balance -= payment;
    users[index].loanAmount -= payment;

    if (users[index].loanAmount < 0)
    {
        users[index].loanAmount = 0;
    }

    /* FULLY PAID CHECK */

    if (users[index].loanAmount <= 0)
    {
        users[index].loanAmount = 0;
        users[index].loanStatus = -1;

        printf(
            "\nCongratulations! Loan fully repaid.\n"
        );
    }

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "Loan Payment",
        payment,
        users[index].balance
    );

    printf("\nLoan payment successful!\n");
}


/* =========================================
   FD CALCULATOR
========================================= */

void fdCalculator(int index)
{
    double principal;

    double annualRate;

    double maturityAmount;

    int years;

    FILE* fp;

    printf("\n====================================");
    printf("\n           FD CALCULATOR");
    printf("\n====================================\n");

    printf("Enter FD Amount: ");

    if (scanf("%lf", &principal) != 1 ||
        principal <= 0) {

        printf("\nInvalid amount!\n");

        clearInputBuffer();
        return;
    }

    if (principal > users[index].balance) {

        printf("\nInsufficient balance!\n");
        return;
    }

    printf("Enter Annual Interest Rate: ");

    if (scanf("%lf", &annualRate) != 1 ||
        annualRate <= 0) {

        printf("\nInvalid interest rate!\n");

        clearInputBuffer();
        return;
    }

    printf("Enter FD Duration (Years): ");

    if (scanf("%d", &years) != 1 ||
        years <= 0) {

        printf("\nInvalid duration!\n");

        clearInputBuffer();
        return;
    }

    maturityAmount = calculateFD(
        principal,
        annualRate,
        years
    );

    users[index].fdAmount += principal;

    users[index].balance -= principal;

    saveUsersToFile();

    saveTransaction(
        users[index].accountNumber,
        "FD Deposit",
        principal,
        users[index].balance
    );

    fp = fopen("fd.txt", "a");

    if (fp != NULL) {

        fprintf(
            fp,
            "%d|%s|%.2lf|%.2lf|%d|%.2lf\n",

            users[index].accountNumber,
            users[index].name,
            principal,
            annualRate,
            years,
            maturityAmount
        );

        fclose(fp);
    }



    printf("\n====================================");

    printf(
        "\nFD Created Successfully!\n"
    );

    printf(
        "\nFD Amount : %.2lf",
        principal
    );

    printf(
        "\nInterest Rate : %.2lf%%",
        annualRate
    );

    printf(
        "\nDuration : %d Years",
        years
    );

    printf(
        "\nMaturity Amount : %.2lf\n",
        maturityAmount
    );


}


void withdrawFD(int index)
{
    FILE* fp;
    FILE* temp;

    int acc;
    char name[50];

    double amount;
    double rate;
    double maturity;

    int years;

    int found = 0;

    if (users[index].fdAmount <= 0)
    {
        printf("\nNo FD found!\n");
        return;
    }

    fp = fopen("fd.txt", "r");

    if (fp == NULL)
    {
        printf("\nFD records not found!\n");
        return;
    }

    temp = fopen("tempFD.txt", "w");

    while (
        fscanf(
            fp,
            "%d|%49[^|]|%lf|%lf|%d|%lf\n",
            &acc,
            name,
            &amount,
            &rate,
            &years,
            &maturity
        ) != EOF
        )
    {
        if (
            acc ==
            users[index].accountNumber
            )
        {
            users[index].balance += maturity;
            users[index].fdAmount = 0;

            saveTransaction(
                users[index].accountNumber,
                "FD Withdraw",
                maturity,
                users[index].balance
            );

            found = 1;
        }
        else
        {
            fprintf(
                temp,
                "%d|%s|%.2lf|%.2lf|%d|%.2lf\n",
                acc,
                name,
                amount,
                rate,
                years,
                maturity
            );
        }
    }

    fclose(fp);
    fclose(temp);

    if (remove("fd.txt") != 0)
    {
        printf(
            "Error deleting fd.txt: %s\n",
            strerror(errno)
        );
    }

    if (rename("tempFD.txt", "fd.txt") != 0)
    {
        printf(
            "Error renaming file: %s\n",
            strerror(errno)
        );
    }

    saveUsersToFile();


    if (found)
    {
        printf(
            "\nFD withdrawn successfully!\n"
        );

        printf(
            "Updated Balance: %.2lf\n",
            users[index].balance
        );
    }
}

