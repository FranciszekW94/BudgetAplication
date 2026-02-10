#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <iostream>
#include <vector>
#include <sstream>

#include "User.h"
#include "XMLFileUsers.h"
#include "HelperMethods.h"

using namespace std;

class UserManager
{
    int loggedInUserId;
    vector<User> users;
    XMLFileUsers xmlFileUsers;

    User getNewUserData();
    int getNewUserId();
    bool loginExists(string login);

public:
    UserManager(string usersFileName)
        : xmlFileUsers(usersFileName), loggedInUserId(0)
    {
        xmlFileUsers.loadUsersFromFile(users);
    };

    void registerUser();
    void loginUser();
    void logoutUser();
    int getLoggedInUserId();
    void changeLoggedInUserPassword();
    bool isUserLoggedIn();
};

#endif
