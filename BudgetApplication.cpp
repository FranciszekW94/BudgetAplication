#include "BudgetApplication.h"

void BudgetApplication::registerUser()
{
    userManager.registerUser();
}

void BudgetApplication::loginUser()
{
    userManager.loginUser();
    if (userManager.isUserLoggedIn())
    {
        transactionManager = new TransactionManager(INCOMES_FILE_NAME, EXPENSES_FILE_NAME, userManager.getLoggedInUserId());
    }
}

int BudgetApplication::getLoggedInUserId()
{
    return userManager.getLoggedInUserId();
}

void BudgetApplication::logoutUser()
{
    userManager.logoutUser();
    delete transactionManager;
    transactionManager = NULL;
}

void BudgetApplication::changeLoggedInUserPassword()
{
    userManager.changeLoggedInUserPassword();
}

void BudgetApplication::addIncome()
{
    transactionManager->addIncome();
}

void BudgetApplication::addExpense()
{
    transactionManager->addExpense();
}

void BudgetApplication::displayCurrentMonthBalance()
{
    transactionManager->displayCurrentMonthBalance();
}

void BudgetApplication::displayPreviousMonthBalance()
{
    transactionManager->displayPreviousMonthBalance();
}

void BudgetApplication::displayCustomPeriodBalance()
{
    transactionManager->displayCustomPeriodBalance();
}
