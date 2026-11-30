#ifndef TRANSACTION_H
#define TRANSACTION_H

void saveTransaction(
    int accountNumber,
    char type[],
    double amount,
    double balance
);

void deposit(int index);

void withdrawMoney(int index);

void moneyTransfer(int index);

void viewTransactionHistory(int index);

#endif