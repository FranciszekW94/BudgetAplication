#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iomanip>

#include "Income.h"
#include "Expense.h"
#include "XMLFileIncomes.h"
#include "XMLFileExpenses.h"
#include "HelperMethods.h"
#include "DateMethods.h"

using namespace std;

class TransactionManager
{
    const int LOGGED_IN_USER_ID;
    vector<Income> incomes;
    vector<Expense> expenses;
    XMLFileIncomes xmlFileIncomes;
    XMLFileExpenses xmlFileExpenses;

    void displayIncomeData(Income income);
    void displayExpenseData(Expense expense);
    Income getNewIncomeData(int loggedInUserId, int lastIncomeId);
    Expense getNewExpenseData(int loggedInUserId, int lastExpenseId);
    string getDate();
    double getAmount();
    string getName();
    double calculateTotalIncomes(vector<Income> incomesToSum);
    double calculateTotalExpenses(vector<Expense> expensesToSum);
    vector<Income> getIncomesFromPeriod(string startDate, string endDate);
    vector<Expense> getExpensesFromPeriod(string startDate, string endDate);
    void sortIncomesByDate(vector<Income>& incomesToSort);
    void sortExpensesByDate(vector<Expense>& expensesToSort);
    void displayBalance(vector<Income> incomesToDisplay, vector<Expense> expensesToDisplay);

public:
    TransactionManager(string incomesFileName, string expensesFileName, int loggedInUserId)
        : xmlFileIncomes(incomesFileName),
          xmlFileExpenses(expensesFileName),
          LOGGED_IN_USER_ID(loggedInUserId)
    {
        xmlFileIncomes.loadLoggedInUserIncomesFromFile(incomes, LOGGED_IN_USER_ID);
        xmlFileExpenses.loadLoggedInUserExpensesFromFile(expenses, LOGGED_IN_USER_ID);
    };

    void addIncome();
    void addExpense();
    void displayCurrentMonthBalance();
    void displayPreviousMonthBalance();
    void displayCustomPeriodBalance();
};

#endif
