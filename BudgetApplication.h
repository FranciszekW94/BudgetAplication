#ifndef BUDGETAPPLICATION_H
#define BUDGETAPPLICATION_H

#include <iostream>

#include "UserManager.h"
#include "TransactionManager.h"

using namespace std;

class BudgetApplication
{
    UserManager userManager;
    TransactionManager *transactionManager;
    const string INCOMES_FILE_NAME;
    const string EXPENSES_FILE_NAME;

public:
    BudgetApplication(string usersFileName, string incomesFileName, string expensesFileName)
        : userManager(usersFileName),
          INCOMES_FILE_NAME(incomesFileName),
          EXPENSES_FILE_NAME(expensesFileName)
    {
        transactionManager = NULL;
    };

    ~BudgetApplication()
    {
        delete transactionManager;
        transactionManager = NULL;
    }

    void registerUser();
    void loginUser();
    int getLoggedInUserId();
    void logoutUser();
    void changeLoggedInUserPassword();
    void addIncome();
    void addExpense();
    void displayCurrentMonthBalance();
    void displayPreviousMonthBalance();
    void displayCustomPeriodBalance();
};

#endif
