#ifndef DATEMETHODS_H
#define DATEMETHODS_H

#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

class DateMethods
{
public:
    static string getTodayDate();
    static int dateToInt(const string& dateStr);
    static string intToDate(int dateInt);
    static int getDaysInMonth(int year, int month);
    static bool isLeapYear(int year);
    static bool isDateValid(const string& dateStr);
    static int compareDates(const string& date1, const string& date2);
    static bool dateInRange(const string& date, const string& start, const string& end);
    static string getFirstDayOfCurrentMonth();
    static string getLastDayOfCurrentMonth();
    static string getFirstDayOfPreviousMonth();
    static string getLastDayOfPreviousMonth();
    static int getYearFromDate(const string& dateStr);
    static int getMonthFromDate(const string& dateStr);
    static int getDayFromDate(const string& dateStr);
};

#endif
