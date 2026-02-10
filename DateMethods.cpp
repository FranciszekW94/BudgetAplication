#include "DateMethods.h"

string DateMethods::getTodayDate()
{
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    ostringstream oss;
    oss << (local->tm_year + 1900) << "-"
        << setfill('0') << setw(2) << (local->tm_mon + 1) << "-"
        << setfill('0') << setw(2) << local->tm_mday;

    return oss.str();
}

int DateMethods::dateToInt(const string& dateStr)
{
    int year = stoi(dateStr.substr(0, 4));
    int month = stoi(dateStr.substr(5, 2));
    int day = stoi(dateStr.substr(8, 2));
    return year * 10000 + month * 100 + day;
}

string DateMethods::intToDate(int dateInt)
{
    int year = dateInt / 10000;
    int month = (dateInt % 10000) / 100;
    int day = dateInt % 100;

    ostringstream oss;
    oss << year << "-"
        << setfill('0') << setw(2) << month << "-"
        << setfill('0') << setw(2) << day;

    return oss.str();
}

int DateMethods::getDaysInMonth(int year, int month)
{
    int daysInMonths[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month < 1 || month > 12)
        return 0;

    if (month == 2)
    {
        bool leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leapYear ? 29 : 28;
    }

    return daysInMonths[month];
}

bool DateMethods::isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool DateMethods::isDateValid(const string& dateStr)
{
    if (dateStr.length() != 10)
        return false;

    if (dateStr[4] != '-' || dateStr[7] != '-')
        return false;

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit(dateStr[i]))
            return false;
    }

    int year = stoi(dateStr.substr(0, 4));
    int month = stoi(dateStr.substr(5, 2));
    int day = stoi(dateStr.substr(8, 2));

    if (year < 2000)
        return false;

    if (month < 1 || month > 12)
        return false;

    int maxDays = getDaysInMonth(year, month);
    if (day < 1 || day > maxDays)
        return false;

    string today = getTodayDate();
    int todayYear = stoi(today.substr(0, 4));
    int todayMonth = stoi(today.substr(5, 2));
    int lastDay = getDaysInMonth(todayYear, todayMonth);

    ostringstream oss;
    oss << todayYear << "-"
        << setfill('0') << setw(2) << todayMonth << "-"
        << setfill('0') << setw(2) << lastDay;
    string maxDate = oss.str();

    if (dateToInt(dateStr) > dateToInt(maxDate))
        return false;

    return true;
}

int DateMethods::compareDates(const string& date1, const string& date2)
{
    int num1 = dateToInt(date1);
    int num2 = dateToInt(date2);

    if (num1 < num2) return -1;
    if (num1 > num2) return 1;
    return 0;
}

bool DateMethods::dateInRange(const string& date, const string& start, const string& end)
{
    int dateInt = dateToInt(date);
    int startInt = dateToInt(start);
    int endInt = dateToInt(end);
    return dateInt >= startInt && dateInt <= endInt;
}

string DateMethods::getFirstDayOfCurrentMonth()
{
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    ostringstream oss;
    oss << (local->tm_year + 1900) << "-"
        << setfill('0') << setw(2) << (local->tm_mon + 1) << "-01";

    return oss.str();
}

string DateMethods::getLastDayOfCurrentMonth()
{
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    int year = local->tm_year + 1900;
    int month = local->tm_mon + 1;
    int lastDay = getDaysInMonth(year, month);

    ostringstream oss;
    oss << year << "-"
        << setfill('0') << setw(2) << month << "-"
        << setfill('0') << setw(2) << lastDay;

    return oss.str();
}

string DateMethods::getFirstDayOfPreviousMonth()
{
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    int year = local->tm_year + 1900;
    int month = local->tm_mon + 1;

    month--;
    if (month == 0)
    {
        month = 12;
        year--;
    }

    ostringstream oss;
    oss << year << "-"
        << setfill('0') << setw(2) << month << "-01";

    return oss.str();
}

string DateMethods::getLastDayOfPreviousMonth()
{
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    int year = local->tm_year + 1900;
    int month = local->tm_mon + 1;

    month--;
    if (month == 0)
    {
        month = 12;
        year--;
    }

    int lastDay = getDaysInMonth(year, month);

    ostringstream oss;
    oss << year << "-"
        << setfill('0') << setw(2) << month << "-"
        << setfill('0') << setw(2) << lastDay;

    return oss.str();
}

int DateMethods::getYearFromDate(const string& dateStr)
{
    return stoi(dateStr.substr(0, 4));
}

int DateMethods::getMonthFromDate(const string& dateStr)
{
    return stoi(dateStr.substr(5, 2));
}

int DateMethods::getDayFromDate(const string& dateStr)
{
    return stoi(dateStr.substr(8, 2));
}
