#ifndef XMLFILEUSERS_H
#define XMLFILEUSERS_H

#include <iostream>
#include <vector>

#include "User.h"
#include "XMLFile.h"
#include "HelperMethods.h"

using namespace std;

class XMLFileUsers : public XMLFile
{
public:
    XMLFileUsers(string fileName);
    void appendUserToFile(User user);
    void loadUsersFromFile(vector<User>& users);
    void saveAllUsersToFile(vector<User>& users);
    int getLastUserId();
};

#endif
