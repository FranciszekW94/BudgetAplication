#ifndef XMLFILE_H
#define XMLFILE_H

#include <iostream>
#include <fstream>
#include <string>
#include "Markup.h"

using namespace std;

class XMLFile
{
protected:
    string XML_FILE_NAME;

public:
    XMLFile(string fileName);
    string getFileName();
    bool fileExists();
};

#endif
