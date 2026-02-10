#include "XMLFileExpenses.h"
#include <cstdlib>
#include <sstream>

XMLFileExpenses::XMLFileExpenses(string fileName)
    : XMLFile(fileName)
{
    lastExpenseId = 0;
}

void XMLFileExpenses::appendExpenseToFile(Expense expense)
{
    CMarkup xml;

    if (fileExists())
    {
        xml.Load(XML_FILE_NAME);
    }
    else
    {
        xml.SetDoc("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
        xml.AddElem("expenses");
    }

    xml.FindElem("expenses");
    xml.IntoElem();

    xml.AddElem("expense");
    xml.IntoElem();
    xml.AddElem("expenseId", HelperMethods::intToString(expense.getExpenseId()).c_str());
    xml.AddElem("userId", HelperMethods::intToString(expense.getUserId()).c_str());
    xml.AddElem("date", expense.getDate().c_str());
    xml.AddElem("item", expense.getItem().c_str());

    ostringstream oss;
    oss << fixed;
    oss.precision(2);
    oss << expense.getAmount();
    xml.AddElem("amount", oss.str().c_str());

    xml.OutOfElem();
    xml.OutOfElem();
    xml.Save(XML_FILE_NAME);
}

void XMLFileExpenses::loadLoggedInUserExpensesFromFile(vector<Expense>& expenses, int loggedInUserId)
{
    CMarkup xml;

    if (!fileExists())
        return;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("expenses");
    xml.IntoElem();

    while (xml.FindElem("expense"))
    {
        xml.IntoElem();

        xml.FindElem("expenseId");
        int expenseId = atoi(xml.GetData().c_str());

        xml.FindElem("userId");
        int userId = atoi(xml.GetData().c_str());

        xml.FindElem("date");
        string date = xml.GetData();

        xml.FindElem("item");
        string item = xml.GetData();

        xml.FindElem("amount");
        double amount = atof(xml.GetData().c_str());

        xml.OutOfElem();

        if (userId == loggedInUserId)
        {
            Expense expense(expenseId, userId, date, item, amount);
            expenses.push_back(expense);
        }

        lastExpenseId = expenseId;
    }
}

int XMLFileExpenses::getLastExpenseId()
{
    return lastExpenseId;
}

void XMLFileExpenses::setLastExpenseId(int id)
{
    lastExpenseId = id;
}

int XMLFileExpenses::getLastExpenseIdFromFile()
{
    CMarkup xml;
    int lastId = 0;

    if (!fileExists())
        return 0;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("expenses");
    xml.IntoElem();

    while (xml.FindElem("expense"))
    {
        xml.IntoElem();
        xml.FindElem("expenseId");
        lastId = atoi(xml.GetData().c_str());
        xml.OutOfElem();
    }

    return lastId;
}
