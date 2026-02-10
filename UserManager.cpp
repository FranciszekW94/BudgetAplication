#include "UserManager.h"
#include <iostream>
#include <string>

using namespace std;

void UserManager::registerUser()
{
    User user = getNewUserData();

    users.push_back(user);
    xmlFileUsers.appendUserToFile(user);

    cout << endl << "Account created successfully" << endl << endl;
}

User UserManager::getNewUserData()
{
    User user;

    user.setUserId(getNewUserId());

    string login;
    do
    {
        cout << "Enter login: ";
        cin >> login;
        user.setLogin(login);
    } while (loginExists(user.getLogin()) == true);

    string password;
    cout << "Enter password: ";
    cin >> password;
    user.setPassword(password);

    cin.ignore();

    string firstName;
    cout << "Enter first name: ";
    getline(cin, firstName);
    user.setName(firstName);

    string lastName;
    cout << "Enter last name: ";
    getline(cin, lastName);
    user.setSurname(lastName);

    return user;
}

int UserManager::getNewUserId()
{
    if (users.empty() == true)
    {
        int idFromFile = xmlFileUsers.getLastUserId();
        return idFromFile + 1;
    }
    else
        return users.back().getUserId() + 1;
}

bool UserManager::loginExists(string login)
{
    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].getLogin() == login)
        {
            cout << endl << "A user with this login already exists." << endl;
            return true;
        }
    }
    return false;
}

void UserManager::loginUser()
{
    string login = "", password = "";
    cout << endl << "Enter login: ";
    cin.ignore();
    getline(cin, login);

    for (auto& user : users)
    {
        if (user.getLogin() == login)
        {
            for (int attemptsLeft = 3; attemptsLeft > 0; attemptsLeft--)
            {
                cout << "Enter password. Attempts remaining: " << attemptsLeft << ": ";
                getline(cin, password);

                if (user.getPassword() == password)
                {
                    cout << endl << "You have been logged in." << endl << endl;
                    loggedInUserId = user.getUserId();
                    return;
                }
            }
            cout << "Incorrect password entered 3 times." << endl;
            loggedInUserId = 0;
            return;
        }
    }
    cout << "No user with this login exists" << endl << endl;
    loggedInUserId = 0;
}

int UserManager::getLoggedInUserId()
{
    return loggedInUserId;
}

void UserManager::logoutUser()
{
    loggedInUserId = 0;
}

void UserManager::changeLoggedInUserPassword()
{
    string newPassword = "";
    cout << "Enter new password: ";
    cin.ignore();
    getline(cin, newPassword);

    for (auto& user : users)
    {
        if (user.getUserId() == loggedInUserId)
        {
            user.setPassword(newPassword);
            cout << "Password has been changed." << endl << endl;
            break;
        }
    }

    xmlFileUsers.saveAllUsersToFile(users);
}

bool UserManager::isUserLoggedIn()
{
    if (loggedInUserId > 0)
        return true;
    else
        return false;
}
