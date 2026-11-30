#include <stdio.h>
#include <string.h>

#include "admin.h"
#include "user.h"
#include "filehandler.h"
#include "report.h"



/* =========================================
   ADMIN LOGIN
========================================= */

void adminLogin()
{
    char username[50];

    char password[50];

    char fileUser[50];

    char filePass[50];

    int found = 0;

    FILE* fp = fopen("admins.txt", "r");

    if (fp == NULL) {

        printf("\nAdmin file not found!\n");
        return;
    }

    printf("\n====================================");
    printf("\n           ADMIN LOGIN");
    printf("\n====================================\n");

    

    printf("Enter Username: ");

    fgets(
        username,
        sizeof(username),
        stdin
    );

    username[strcspn(username, "\n")] = '\0';

    printf("Enter Password: ");

    fgets(
        password,
        sizeof(password),
        stdin
    );

    password[strcspn(password, "\n")] = '\0';

    while (
        fscanf(
            fp,
            "%49[^|]|%49[^\n]\n",

            fileUser,
            filePass
        ) != EOF
        ) {

        if (
            strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0
            ) {

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found) {

        printf("\nLogin Successful!\n");

        adminDashboard();
    }
    else {

        printf("\nInvalid admin credentials!\n");
    }
}



/* =========================================
   ADMIN DASHBOARD
========================================= */

void adminDashboard()
{
    int choice;

    do {

        printf("\n====================================");
        printf("\n         ADMIN DASHBOARD");
        printf("\n====================================");

        printf("\n1. View All Users");
        printf("\n2. Search User");
        printf("\n3. Delete / Freeze Accounts");
        printf("\n4. Monitor Transactions");
        printf("\n5. Generate Reports");
        printf("\n6. Manage Loans / FDs");
        printf("\n7. Logout");

        printf("\n\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("\nInvalid input!\n");

            clearInputBuffer();

            continue;
        }

        switch (choice) {

        case 1:
            viewAllUsers();
            break;

        case 2:
            searchUser();
            break;

        case 3:
            manageAccounts();
            break;

        case 4:
            monitorTransactions();
            break;

        case 5:
            generateReports();
            break;

        case 6:
            manageLoansFDs();
            break;

        case 7:
            printf("\nLogging out...\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 7);
}

/* =========================================
   SEARCH USER
========================================= */

void searchUser()
{
    int acc;

    clearInputBuffer();
    acc = readInteger("\nEnter Account Number: ");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].accountNumber == acc)
        {
            printf("\n====================================");
            printf("\n          USER DETAILS");
            printf("\n====================================");

            printf("\nAccount No : %d",
                users[i].accountNumber);

            printf("\nName       : %s",
                users[i].name);

            printf("\nAge        : %d",
                users[i].age);

            printf("\nPhone      : %s",
                users[i].phone);

            printf("\nAddress    : %s",
                users[i].address);

            printf("\nBalance    : %.2f",
                users[i].balance);

            if (users[i].loanStatus == 0)
            {
                printf(
                    "\nLoan       : Pending (%.2f)",
                    users[i].loanAmount
                );
            }
            else if (users[i].loanStatus == 1)
            {
                printf(
                    "\nLoan       : Active (%.2f)",
                    users[i].loanAmount
                );
            }
            else if (users[i].loanStatus == 2)
            {
                printf(
                    "\nLoan       : Rejected"
                );
            }
            else
            {
                printf(
                    "\nLoan       : None"
                );
            }

            printf("\nFD         : %.2f",
                users[i].fdAmount);

            printf(
                "\nStatus     : %s\n",
                users[i].status ?
                "ACTIVE" :
                "FROZEN"
            );

            return;
        }
    }

    printf("\nAccount not found!\n");
}


/* =========================================
   VIEW ALL USERS
========================================= */

void viewAllUsers()
{
    if (userCount == 0) {

        printf("\n====================================");
        printf("\n       USER DETAILS");
        printf("\n====================================");

        printf("\nNo users found!\n");
        return;
    }

    printf("\n================================================================================================");

    printf(
        "\n%-10s %-20s %-15s %-12s %-12s",

        "ACC NO",
        "NAME",
        "PHONE",
        "BALANCE",
        "STATUS"
    );

    printf("\n================================================================================================\n");

    for (int i = 0; i < userCount; i++) {

        printf(
            "%-10d %-20s %-15s %-12.2lf %-12s\n",

            users[i].accountNumber,
            users[i].name,
            users[i].phone,
            users[i].balance,

            users[i].status == 1 ?
            "ACTIVE" : "FROZEN"
        );
    }
}



/* =========================================
   ACCOUNT MANAGEMENT
========================================= */

void manageAccounts()
{
    int choice;

    do {

        printf("\n====================================");
        printf("\n       ACCOUNT MANAGEMENT");
        printf("\n====================================");

        printf("\n1. Freeze Account");
        printf("\n2. Unfreeze Account");
        printf("\n3. Delete Account");
        printf("\n4. Back");

        printf("\n\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {

            clearInputBuffer();

            printf("\nInvalid input!\n");

            continue;
        }

        switch (choice) {

        case 1:
            freezeAccount();
            break;

        case 2:
            unfreezeAccount();
            break;

        case 3:
            deleteAccount();
            break;

        case 4:
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 4);
}



/* =========================================
   FREEZE ACCOUNT
========================================= */

void freezeAccount()
{
    int acc;

    clearInputBuffer();

    acc = readInteger("\nEnter Account Number: ");

    for (int i = 0; i < userCount; i++) {

        if (users[i].accountNumber == acc) {

            users[i].status = 0;

            saveUsersToFile();

            printf("\nAccount frozen successfully!\n");

            return;
        }
    }

    printf("\nAccount not found!\n");
}



/* =========================================
   UNFREEZE ACCOUNT
========================================= */

void unfreezeAccount()
{
    int acc;

    clearInputBuffer();

    acc = readInteger("\nEnter Account Number: ");

    for (int i = 0; i < userCount; i++) {

        if (users[i].accountNumber == acc) {

            users[i].status = 1;

            saveUsersToFile();

            printf("\nAccount unfrozen successfully!\n");

            return;
        }
    }

    printf("\nAccount not found!\n");
}



/* =========================================
   DELETE ACCOUNT
========================================= */

void deleteAccount()
{
    int acc;

    int found = 0;

    clearInputBuffer();

    acc = readInteger("\nEnter Account Number: ");



    /* =========================================
       DELETE USER FROM ARRAY
    ========================================= */

    for (int i = 0; i < userCount; i++) {

        if (users[i].accountNumber == acc) {

            for (
                int j = i;
                j < userCount - 1;
                j++
                ) {

                users[j] = users[j + 1];
            }

            userCount--;

            found = 1;

            break;
        }
    }

    if (!found) {

        printf("\nAccount not found!\n");

        return;
    }



    /* =========================================
       SAVE UPDATED USERS
    ========================================= */

    saveUsersToFile();



    /* =========================================
       DELETE LOAN RECORDS
    ========================================= */

    


    /* =========================================
       DELETE FD RECORDS
    ========================================= */
    FILE* fp;
    FILE* temp;

    fp = fopen("fd.txt", "r");

    temp = fopen("tempFD.txt", "w");

    if (fp != NULL && temp != NULL) {

        int accountNumber;

        char name[50];

        double amount;

        double rate;

        int years;

        double maturity;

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

            if (accountNumber != acc) {

                fprintf(
                    temp,
                    "%d|%s|%.2lf|%.2lf|%d|%.2lf\n",

                    accountNumber,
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

        remove("fd.txt");

        rename("tempFD.txt", "fd.txt");
    }



    /* =========================================
       DELETE TRANSACTION RECORDS
    ========================================= */

    fp = fopen("transactions.txt", "r");
    temp = fopen("tempTransactions.txt", "w");

    if (fp != NULL && temp != NULL)
    {
        int accountNumber;

        char type[50];
        char date[50];

        double amount;
        double balance;

        while (
            fscanf(
                fp,
                "%d|%49[^|]|%lf|%lf|%49[^\n]\n",
                &accountNumber,
                type,
                &amount,
                &balance,
                date
            ) == 5
            )
        {
            if (accountNumber != acc)
            {
                fprintf(
                    temp,
                    "%d|%s|%.2lf|%.2lf|%s\n",
                    accountNumber,
                    type,
                    amount,
                    balance,
                    date
                );
            }
        }

        fclose(fp);
        fclose(temp);

        remove("transactions.txt");
        rename(
            "tempTransactions.txt",
            "transactions.txt"
        );
    }


    printf("\nAccount deleted successfully!\n");
}



/* =========================================
   MONITOR TRANSACTIONS
========================================= */

void monitorTransactions()
{
    FILE* fp;

    int accNum;
    char type[50];
    char date[50];

    double amount;
    double balance;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo transaction records found!\n");
        return;
    }

    printf("\n================================================================================");
    printf("\n%-10s %-20s %-12s %-12s %-20s",
        "ACC NO",
        "TYPE",
        "AMOUNT",
        "BALANCE",
        "DATE");
    printf("\n================================================================================\n");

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
        printf(
            "%-10d %-20s %-12.2lf %-12.2lf %-20s\n",
            accNum,
            type,
            amount,
            balance,
            date
        );
    }

    fclose(fp);
}


/* =========================================
   MANAGE LOANS / FDs
========================================= */

void manageLoansFDs()
{
    int choice;

    do
    {
        printf("\n====================================");
        printf("\n      MANAGE LOANS / FDs");
        printf("\n====================================");

        printf("\n1. View Active Loans");
        printf("\n2. View Pending Loans");
        printf("\n3. Approve Loan");
        printf("\n4. Reject Loan");
        printf("\n5. Close Loan");
        printf("\n6. View Active FDs");
        printf("\n7. Release FD");
        printf("\n8. Back");

        printf("\n\nEnter Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            clearInputBuffer();

            continue;
        }

        switch (choice)
        {
        case 1:
            viewActiveLoans();
            break;

        case 2:
            viewPendingLoans();
            break;

        case 3:
            approveLoan();
            break;

        case 4:
            rejectLoan();
            break;

        case 5:
            closeLoan();
            break;

        case 6:
            viewActiveFDs();
            break;

        case 7:
            releaseFD();
            break;

        case 8:
            break;

        default:
            printf("\nInvalid Choice!\n");
        }

    } while (choice != 8);
}



void viewActiveLoans()
{
    int found = 0;

    printf("\n====================================");
    printf("\n        ACTIVE LOANS");
    printf("\n====================================\n");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].loanStatus == 1)
        {
            printf(
                "ACC: %d | NAME: %s | LOAN: %.2lf\n",
                users[i].accountNumber,
                users[i].name,
                users[i].loanAmount
            );

            found = 1;
        }
    }

    if (!found)
    {
        printf("No active loans found.\n");
    }
}



void viewPendingLoans()
{
    int found = 0;

    printf("\n====================================");
    printf("\n       PENDING LOANS");
    printf("\n====================================\n");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].loanStatus == 0)
        {
            printf(
                "ACC: %d | NAME: %s | REQUESTED: %.2lf\n",
                users[i].accountNumber,
                users[i].name,
                users[i].loanAmount
            );

            found = 1;
        }
    }

    if (!found)
    {
        printf("No pending loans found.\n");
    }
}



void approveLoan()
{
    int acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].accountNumber == acc)
        {
            if (users[i].loanStatus != 0)
            {
                printf("\nLoan request not pending.\n");
                return;
            }

            users[i].loanStatus = 1;

            users[i].balance += users[i].loanAmount;

            saveUsersToFile();

            saveTransaction(
                acc,
                "Loan Approved",
                users[i].loanAmount,
                users[i].balance
            );

            printf("\nLoan approved successfully!\n");

            return;
        }
    }

    printf("\nAccount not found!\n");
}



void rejectLoan()
{
    int acc;

    clearInputBuffer();

    acc = readInteger("\nEnter Account Number: ");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].accountNumber == acc)
        {
            if (users[i].loanStatus != 0)
            {
                printf(
                    "\nNo pending loan request found.\n"
                );

                return;
            }
            users[i].loanAmount = 0;
            users[i].loanStatus = 2;

            saveUsersToFile();

            printf("\nLoan rejected successfully!\n");

            return;
        }
    }

    printf("\nAccount not found!\n");
}


void closeLoan()
{
    int acc;

    clearInputBuffer();

    acc = readInteger("\nEnter Account Number: ");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].accountNumber == acc)
        {
            if (users[i].loanStatus == 0)
            {
                printf(
                    "\nLoan request is still pending.\n"
                );

                return;
            }

            if (users[i].loanStatus == 2)
            {
                printf(
                    "\nLoan was already rejected.\n"
                );

                return;
            }

            if (users[i].loanStatus != 1)
            {
                printf(
                    "\nNo active loan found!\n"
                );

                return;
            }

            users[i].loanAmount = 0;
            users[i].loanStatus = -1;

            saveUsersToFile();

            saveTransaction(
                acc,
                "Loan Closed",
                0,
                users[i].balance
            );

            printf(
                "\nLoan closed successfully!\n"
            );

            return;
        }
    }

    printf("\nAccount not found!\n");
}


void viewActiveFDs()
{
    int found = 0;

    printf("\n====================================");
    printf("\n          ACTIVE FDs");
    printf("\n====================================\n");

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].fdAmount > 0)
        {
            printf(
                "ACC: %d | NAME: %s | FD: %.2lf\n",
                users[i].accountNumber,
                users[i].name,
                users[i].fdAmount
            );

            found = 1;
        }
    }

    if (!found)
    {
        printf("No active FDs found.\n");
    }
}


void releaseFD()
{
    int acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].accountNumber == acc)
        {
            if (users[i].fdAmount <= 0)
            {
                printf("\nNo FD found.\n");
                return;
            }

            users[i].balance += users[i].fdAmount;

            users[i].fdAmount = 0;

            saveUsersToFile();

            printf("\nFD released successfully!\n");

            return;
        }
    }

    printf("\nAccount not found!\n");
}