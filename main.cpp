#include <iostream>
#include "BudgetApplication.h"
#include <cstdlib>

using namespace std;

int main()
{
    BudgetApplication app("users.xml", "incomes.xml", "expenses.xml");

    while (true)
    {
        if (app.getLoggedInUserId() == 0)
        {
            cout << ">>> MAIN MENU <<<" << endl;
            cout << "1. Registration" << endl;
            cout << "2. Login" << endl;
            cout << "9. Exit" << endl;
            cout << "Your choice: ";

            char choice;
            cin >> choice;

            switch (choice)
            {
            case '1':
                app.registerUser();
                break;
            case '2':
                app.loginUser();
                break;
            case '9':
                exit(0);
                break;
            default:
                cout << endl << "There is no such option in the menu." << endl << endl;
                break;
            }
        }
        else
        {
            cout << ">>> USER MENU <<<" << endl;
            cout << "---------------------------" << endl;
            cout << "1. Add income" << endl;
            cout << "2. Add expense" << endl;
            cout << "3. Current month balance" << endl;
            cout << "4. Previous month balance" << endl;
            cout << "5. Custom period balance" << endl;
            cout << "---------------------------" << endl;
            cout << "6. Change password" << endl;
            cout << "7. Logout" << endl;
            cout << "---------------------------" << endl;
            cout << "Your choice: ";

            char choice;
            cin >> choice;
            cin.ignore();

            switch (choice)
            {
            case '1':
                app.addIncome();
                break;
            case '2':
                app.addExpense();
                break;
            case '3':
                app.displayCurrentMonthBalance();
                break;
            case '4':
                app.displayPreviousMonthBalance();
                break;
            case '5':
                app.displayCustomPeriodBalance();
                break;
            case '6':
                app.changeLoggedInUserPassword();
                break;
            case '7':
                app.logoutUser();
                break;
            default:
                cout << endl << "There is no such option in the menu." << endl << endl;
                break;
            }
        }
    }

    return 0;
}
