#ifndef XMLFILEEXPENSES_H
#define XMLFILEEXPENSES_H

#include <iostream>
#include <vector>

#include "Expense.h"
#include "XMLFile.h"
#include "HelperMethods.h"

using namespace std;

class XMLFileExpenses : public XMLFile
{
    int lastExpenseId;

public:
    XMLFileExpenses(string fileName);
    void appendExpenseToFile(Expense expense);
    void loadLoggedInUserExpensesFromFile(vector<Expense>& expenses, int loggedInUserId);
    int getLastExpenseId();
    void setLastExpenseId(int id);
    int getLastExpenseIdFromFile();
};

#endif
