#include <stdio.h>
#include "user.h"

void saveUsersToFile()
{
    FILE* fp = fopen("users.txt", "w");

    if (fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }

    for (int i = 0; i < userCount; i++)
    {
        fprintf(
            fp,
            "%d|%s|%d|%s|%s|%s|%.2lf|%d|%.2lf|%d|%.2lf\n",
            users[i].accountNumber,
            users[i].name,
            users[i].age,
            users[i].pin,
            users[i].phone,
            users[i].address,
            users[i].balance,
            users[i].status,
            users[i].loanAmount,
            users[i].loanStatus,
            users[i].fdAmount
        );
    }

    fclose(fp);
}

void loadUsersFromFile()
{
    FILE* fp = fopen("users.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    userCount = 0;

    while (
        fscanf(
            fp,
            "%d|%49[^|]|%d|%4[^|]|%19[^|]|%99[^|]|%lf|%d|%lf|%d|%lf",

            &users[userCount].accountNumber,
            users[userCount].name,
            &users[userCount].age,
            users[userCount].pin,
            users[userCount].phone,
            users[userCount].address,
            &users[userCount].balance,
            &users[userCount].status,
            &users[userCount].loanAmount,
            &users[userCount].loanStatus,
            &users[userCount].fdAmount

        ) == 11
        )
    {
        userCount++;

        if (userCount >= MAX_USERS)
        {
            break;
        }
    }

    fclose(fp);
}