#ifndef XMLFILEINCOMES_H
#define XMLFILEINCOMES_H

#include <iostream>
#include <vector>

#include "Income.h"
#include "XMLFile.h"
#include "HelperMethods.h"

using namespace std;

class XMLFileIncomes : public XMLFile
{
    int lastIncomeId;

public:
    XMLFileIncomes(string fileName);
    void appendIncomeToFile(Income income);
    void loadLoggedInUserIncomesFromFile(vector<Income>& incomes, int loggedInUserId);
    int getLastIncomeId();
    void setLastIncomeId(int id);
    int getLastIncomeIdFromFile();
};

#endif
