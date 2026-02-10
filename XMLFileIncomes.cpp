#include "XMLFileIncomes.h"
#include <cstdlib>
#include <sstream>

XMLFileIncomes::XMLFileIncomes(string fileName)
    : XMLFile(fileName)
{
    lastIncomeId = 0;
}

void XMLFileIncomes::appendIncomeToFile(Income income)
{
    CMarkup xml;

    if (fileExists())
    {
        xml.Load(XML_FILE_NAME);
    }
    else
    {
        xml.SetDoc("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
        xml.AddElem("incomes");
    }

    xml.FindElem("incomes");
    xml.IntoElem();

    xml.AddElem("income");
    xml.IntoElem();
    xml.AddElem("incomeId", HelperMethods::intToString(income.getIncomeId()).c_str());
    xml.AddElem("userId", HelperMethods::intToString(income.getUserId()).c_str());
    xml.AddElem("date", income.getDate().c_str());
    xml.AddElem("item", income.getItem().c_str());

    ostringstream oss;
    oss << fixed;
    oss.precision(2);
    oss << income.getAmount();
    xml.AddElem("amount", oss.str().c_str());

    xml.OutOfElem();
    xml.OutOfElem();
    xml.Save(XML_FILE_NAME);
}

void XMLFileIncomes::loadLoggedInUserIncomesFromFile(vector<Income>& incomes, int loggedInUserId)
{
    CMarkup xml;

    if (!fileExists())
        return;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("incomes");
    xml.IntoElem();

    while (xml.FindElem("income"))
    {
        xml.IntoElem();

        xml.FindElem("incomeId");
        int incomeId = atoi(xml.GetData().c_str());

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
            Income income(incomeId, userId, date, item, amount);
            incomes.push_back(income);
        }

        lastIncomeId = incomeId;
    }
}

int XMLFileIncomes::getLastIncomeId()
{
    return lastIncomeId;
}

void XMLFileIncomes::setLastIncomeId(int id)
{
    lastIncomeId = id;
}

int XMLFileIncomes::getLastIncomeIdFromFile()
{
    CMarkup xml;
    int lastId = 0;

    if (!fileExists())
        return 0;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("incomes");
    xml.IntoElem();

    while (xml.FindElem("income"))
    {
        xml.IntoElem();
        xml.FindElem("incomeId");
        lastId = atoi(xml.GetData().c_str());
        xml.OutOfElem();
    }

    return lastId;
}
