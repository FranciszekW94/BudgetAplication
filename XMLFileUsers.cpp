#include "XMLFileUsers.h"

XMLFileUsers::XMLFileUsers(string fileName)
    : XMLFile(fileName) {}

void XMLFileUsers::appendUserToFile(User user)
{
    CMarkup xml;

    if (fileExists())
    {
        xml.Load(XML_FILE_NAME);
    }
    else
    {
        xml.SetDoc("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
        xml.AddElem("users");
    }

    xml.FindElem("users");
    xml.IntoElem();

    xml.AddElem("user");
    xml.IntoElem();
    xml.AddElem("userId", HelperMethods::intToString(user.getUserId()).c_str());
    xml.AddElem("login", user.getLogin().c_str());
    xml.AddElem("password", user.getPassword().c_str());
    xml.AddElem("name", user.getName().c_str());
    xml.AddElem("surname", user.getSurname().c_str());
    xml.OutOfElem();

    xml.OutOfElem();
    xml.Save(XML_FILE_NAME);
}

void XMLFileUsers::loadUsersFromFile(vector<User>& users)
{
    CMarkup xml;

    if (!fileExists())
        return;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("users");
    xml.IntoElem();

    while (xml.FindElem("user"))
    {
        User user;
        xml.IntoElem();

        xml.FindElem("userId");
        user.setUserId(atoi(xml.GetData().c_str()));

        xml.FindElem("login");
        user.setLogin(xml.GetData());

        xml.FindElem("password");
        user.setPassword(xml.GetData());

        xml.FindElem("name");
        user.setName(xml.GetData());

        xml.FindElem("surname");
        user.setSurname(xml.GetData());

        xml.OutOfElem();
        users.push_back(user);
    }
}

void XMLFileUsers::saveAllUsersToFile(vector<User>& users)
{
    CMarkup xml;
    xml.SetDoc("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n");
    xml.AddElem("users");
    xml.IntoElem();

    for (int i = 0; i < users.size(); i++)
    {
        xml.AddElem("user");
        xml.IntoElem();
        xml.AddElem("userId", HelperMethods::intToString(users[i].getUserId()).c_str());
        xml.AddElem("login", users[i].getLogin().c_str());
        xml.AddElem("password", users[i].getPassword().c_str());
        xml.AddElem("name", users[i].getName().c_str());
        xml.AddElem("surname", users[i].getSurname().c_str());
        xml.OutOfElem();
    }

    xml.OutOfElem();
    xml.Save(XML_FILE_NAME);
}

int XMLFileUsers::getLastUserId()
{
    CMarkup xml;
    int lastId = 0;

    if (!fileExists())
        return 0;

    xml.Load(XML_FILE_NAME);
    xml.FindElem("users");
    xml.IntoElem();

    while (xml.FindElem("user"))
    {
        xml.IntoElem();
        xml.FindElem("userId");
        lastId = atoi(xml.GetData().c_str());
        xml.OutOfElem();
    }

    return lastId;
}
