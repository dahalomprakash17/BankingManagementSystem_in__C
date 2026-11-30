#ifndef CALCULATOR_H
#define CALCULATOR_H

double calculateEMI(
    double principal,
    double annualRate,
    int months
);

double calculateFD(
    double principal,
    double annualRate,
    int years
);

void loanCalculator(int index);

void fdCalculator(int index);

void repayLoan(int index);

void withdrawFD(int index);


#endif