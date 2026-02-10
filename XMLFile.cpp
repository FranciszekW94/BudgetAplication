#include "XMLFile.h"

XMLFile::XMLFile(string fileName)
    : XML_FILE_NAME(fileName) {}

string XMLFile::getFileName()
{
    return XML_FILE_NAME;
}

bool XMLFile::fileExists()
{
    ifstream file(XML_FILE_NAME.c_str());
    return file.good();
}
