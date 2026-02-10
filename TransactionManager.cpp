#include "TransactionManager.h"
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

void TransactionManager::addIncome()
{
    cout << endl << ">>> ADDING NEW INCOME <<<" << endl << endl;
    Income income = getNewIncomeData(LOGGED_IN_USER_ID, xmlFileIncomes.getLastIncomeIdFromFile());

    incomes.push_back(income);
    xmlFileIncomes.appendIncomeToFile(income);

    cout << endl << "Income has been added." << endl << endl;
}

void TransactionManager::addExpense()
{
    cout << endl << ">>> ADDING NEW EXPENSE <<<" << endl << endl;
    Expense expense = getNewExpenseData(LOGGED_IN_USER_ID, xmlFileExpenses.getLastExpenseIdFromFile());

    expenses.push_back(expense);
    xmlFileExpenses.appendExpenseToFile(expense);

    cout << endl << "Expense has been added." << endl << endl;
}

Income TransactionManager::getNewIncomeData(int loggedInUserId, int lastIncomeId)
{
    Income income;

    income.setIncomeId(lastIncomeId + 1);
    income.setUserId(loggedInUserId);

    string date = getDate();
    income.setDate(date);

    string name = getName();
    income.setItem(name);

    double amount = getAmount();
    income.setAmount(amount);

    return income;
}

Expense TransactionManager::getNewExpenseData(int loggedInUserId, int lastExpenseId)
{
    Expense expense;

    expense.setExpenseId(lastExpenseId + 1);
    expense.setUserId(loggedInUserId);

    string date = getDate();
    expense.setDate(date);

    string name = getName();
    expense.setItem(name);

    double amount = getAmount();
    expense.setAmount(amount);

    return expense;
}

string TransactionManager::getDate()
{
    string date = "";
    cout << "Enter date (YYYY-MM-DD) or press ENTER to use today's date (" << DateMethods::getTodayDate() << "): ";

    getline(cin, date);

    if (date.empty())
    {
        date = DateMethods::getTodayDate();
        cout << "Today's date used: " << date << endl;
        return date;
    }

    while (!DateMethods::isDateValid(date))
    {
        cout << "Invalid date. Enter date in YYYY-MM-DD format (from 2000-01-01 to end of current month): ";
        getline(cin, date);

        if (date.empty())
        {
            date = DateMethods::getTodayDate();
            cout << "Today's date used: " << date << endl;
            return date;
        }
    }

    return date;
}

double TransactionManager::getAmount()
{
    string input = "";
    double amount = 0;

    while (true)
    {
        cout << "Enter amount: ";
        getline(cin, input);

        stringstream ss(input);
        if (ss >> amount && amount > 0)
            break;
        cout << "Invalid amount. Enter a number greater than 0." << endl;
    }

    return amount;
}

string TransactionManager::getName()
{
    string name = "";
    cout << "Enter operation name: ";
    getline(cin, name);
    return name;
}

void TransactionManager::displayIncomeData(Income income)
{
    cout << "Date: " << income.getDate()
         << "  |  " << income.getItem()
         << "  |  " << fixed << setprecision(2) << income.getAmount() << " PLN" << endl;
}

void TransactionManager::displayExpenseData(Expense expense)
{
    cout << "Date: " << expense.getDate()
         << "  |  " << expense.getItem()
         << "  |  " << fixed << setprecision(2) << expense.getAmount() << " PLN" << endl;
}

double TransactionManager::calculateTotalIncomes(vector<Income> incomesToSum)
{
    double total = 0;
    for (int i = 0; i < incomesToSum.size(); i++)
    {
        total += incomesToSum[i].getAmount();
    }
    return total;
}

double TransactionManager::calculateTotalExpenses(vector<Expense> expensesToSum)
{
    double total = 0;
    for (int i = 0; i < expensesToSum.size(); i++)
    {
        total += expensesToSum[i].getAmount();
    }
    return total;
}

vector<Income> TransactionManager::getIncomesFromPeriod(string startDate, string endDate)
{
    vector<Income> incomesFromPeriod;

    int startInt = DateMethods::dateToInt(startDate);
    int endInt = DateMethods::dateToInt(endDate);

    for (int i = 0; i < incomes.size(); i++)
    {
        int dateInt = DateMethods::dateToInt(incomes[i].getDate());
        if (dateInt >= startInt && dateInt <= endInt)
        {
            incomesFromPeriod.push_back(incomes[i]);
        }
    }

    return incomesFromPeriod;
}

vector<Expense> TransactionManager::getExpensesFromPeriod(string startDate, string endDate)
{
    vector<Expense> expensesFromPeriod;

    int startInt = DateMethods::dateToInt(startDate);
    int endInt = DateMethods::dateToInt(endDate);

    for (int i = 0; i < expenses.size(); i++)
    {
        int dateInt = DateMethods::dateToInt(expenses[i].getDate());
        if (dateInt >= startInt && dateInt <= endInt)
        {
            expensesFromPeriod.push_back(expenses[i]);
        }
    }

    return expensesFromPeriod;
}

void TransactionManager::sortIncomesByDate(vector<Income>& incomesToSort)
{
    for (int i = 0; i < (int)incomesToSort.size() - 1; i++)
    {
        for (int j = 0; j < (int)incomesToSort.size() - 1 - i; j++)
        {
            int date1 = DateMethods::dateToInt(incomesToSort[j].getDate());
            int date2 = DateMethods::dateToInt(incomesToSort[j + 1].getDate());
            if (date1 > date2)
            {
                Income temp = incomesToSort[j];
                incomesToSort[j] = incomesToSort[j + 1];
                incomesToSort[j + 1] = temp;
            }
        }
    }
}

void TransactionManager::sortExpensesByDate(vector<Expense>& expensesToSort)
{
    for (int i = 0; i < (int)expensesToSort.size() - 1; i++)
    {
        for (int j = 0; j < (int)expensesToSort.size() - 1 - i; j++)
        {
            int date1 = DateMethods::dateToInt(expensesToSort[j].getDate());
            int date2 = DateMethods::dateToInt(expensesToSort[j + 1].getDate());
            if (date1 > date2)
            {
                Expense temp = expensesToSort[j];
                expensesToSort[j] = expensesToSort[j + 1];
                expensesToSort[j + 1] = temp;
            }
        }
    }
}

void TransactionManager::displayBalance(vector<Income> incomesToDisplay, vector<Expense> expensesToDisplay)
{
    sortIncomesByDate(incomesToDisplay);
    sortExpensesByDate(expensesToDisplay);

    cout << endl << "--- INCOMES ---" << endl;
    if (incomesToDisplay.empty())
    {
        cout << "No incomes in the selected period." << endl;
    }
    else
    {
        for (int i = 0; i < incomesToDisplay.size(); i++)
        {
            displayIncomeData(incomesToDisplay[i]);
        }
    }

    cout << endl << "--- EXPENSES ---" << endl;
    if (expensesToDisplay.empty())
    {
        cout << "No expenses in the selected period." << endl;
    }
    else
    {
        for (int i = 0; i < expensesToDisplay.size(); i++)
        {
            displayExpenseData(expensesToDisplay[i]);
        }
    }

    double totalIncomes = calculateTotalIncomes(incomesToDisplay);
    double totalExpenses = calculateTotalExpenses(expensesToDisplay);
    double balance = totalIncomes - totalExpenses;

    cout << endl << "===============================" << endl;
    cout << "Total incomes:    " << fixed << setprecision(2) << totalIncomes << " PLN" << endl;
    cout << "Total expenses:   " << fixed << setprecision(2) << totalExpenses << " PLN" << endl;
    cout << "-------------------------------" << endl;
    cout << "BALANCE:          " << fixed << setprecision(2) << balance << " PLN" << endl;
    cout << "===============================" << endl << endl;
}

void TransactionManager::displayCurrentMonthBalance()
{
    string start = DateMethods::getFirstDayOfCurrentMonth();
    string end = DateMethods::getLastDayOfCurrentMonth();

    cout << endl << ">>> CURRENT MONTH BALANCE <<<" << endl;
    cout << "Period: " << start << " to " << end << endl;

    vector<Income> incomesFromPeriod = getIncomesFromPeriod(start, end);
    vector<Expense> expensesFromPeriod = getExpensesFromPeriod(start, end);

    displayBalance(incomesFromPeriod, expensesFromPeriod);
}

void TransactionManager::displayPreviousMonthBalance()
{
    string start = DateMethods::getFirstDayOfPreviousMonth();
    string end = DateMethods::getLastDayOfPreviousMonth();

    cout << endl << ">>> PREVIOUS MONTH BALANCE <<<" << endl;
    cout << "Period: " << start << " to " << end << endl;

    vector<Income> incomesFromPeriod = getIncomesFromPeriod(start, end);
    vector<Expense> expensesFromPeriod = getExpensesFromPeriod(start, end);

    displayBalance(incomesFromPeriod, expensesFromPeriod);
}

void TransactionManager::displayCustomPeriodBalance()
{
    cout << endl << ">>> CUSTOM PERIOD BALANCE <<<" << endl;

    string startDate = "";
    string endDate = "";

    cout << "Enter start date (YYYY-MM-DD): ";
    getline(cin, startDate);

    while (!DateMethods::isDateValid(startDate))
    {
        cout << "Invalid date. Enter date in YYYY-MM-DD format: ";
        getline(cin, startDate);
    }

    cout << "Enter end date (YYYY-MM-DD): ";
    getline(cin, endDate);

    while (!DateMethods::isDateValid(endDate))
    {
        cout << "Invalid date. Enter date in YYYY-MM-DD format: ";
        getline(cin, endDate);
    }

    int startInt = DateMethods::dateToInt(startDate);
    int endInt = DateMethods::dateToInt(endDate);

    if (startInt > endInt)
    {
        cout << "Start date cannot be later than end date." << endl;
        return;
    }

    cout << "Period: " << startDate << " to " << endDate << endl;

    vector<Income> incomesFromPeriod = getIncomesFromPeriod(startDate, endDate);
    vector<Expense> expensesFromPeriod = getExpensesFromPeriod(startDate, endDate);

    displayBalance(incomesFromPeriod, expensesFromPeriod);
}
