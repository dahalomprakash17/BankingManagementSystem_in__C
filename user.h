#ifndef USER_H
#define USER_H

#define MAX_USERS 100
#define MAX_TRIES 3
#define INITIAL_DEPOSIT 1000.00

struct User
{
    int accountNumber;
    char name[50];
    int age;
    char pin[5];
    char phone[20];
    char address[100];

    double balance;

    int status;

    double loanAmount;
    int loanStatus;
    double fdAmount;

    
};

extern struct User users[MAX_USERS];
extern int userCount;

void userMenu();

void registerUser();

void userLogin();

void userDashboard(int index);

void clearInputBuffer();

int isValidName(char name[]);

int isValidPhone(char phone[]);

int phoneExists(char phone[]);

int readInteger(const char* prompt);


#endif