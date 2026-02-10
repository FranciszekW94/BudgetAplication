# Budget Application

A console-based personal budget management application written in C++. Track your incomes and expenses, view balances for different time periods, and manage multiple user accounts — all with XML file persistence.

## Features

- **User Management**
  - Registration with unique login, password, name, and surname
  - Login with 3 password attempts
  - Password change
  - Logout

- **Income & Expense Tracking**
  - Add income with date, item name, and amount
  - Add expense with date, item name, and amount
  - Date validation (format: `YYYY-MM-DD`, range: `2000-01-01` to end of current month)

- **Balance Reports**
  - Current month balance
  - Previous month balance
  - Custom date range balance
  - Sorted by date, with totals and net balance

- **Data Persistence**
  - XML file storage using CMarkup library
  - Separate files for users, incomes, and expenses
  - Automatic ID assignment (last ID + 1)

## Project Structure

```
Budget_Application/
├── main.cpp                  # Entry point, main menu loop
├── BudgetApplication.h/.cpp  # Facade class delegating to managers
├── UserManager.h/.cpp        # User registration, login, password management
├── TransactionManager.h/.cpp # Income/expense operations, balance display
├── XMLFile.h/.cpp            # Base class for XML file operations
├── XMLFileUsers.h/.cpp       # Users XML file handler
├── XMLFileIncomes.h/.cpp     # Incomes XML file handler
├── XMLFileExpenses.h/.cpp    # Expenses XML file handler
├── User.h/.cpp               # User data class
├── Income.h/.cpp             # Income data class
├── Expense.h/.cpp            # Expense data class
├── HelperMethods.h/.cpp      # Utility methods (type conversions, input)
├── DateMethods.h/.cpp        # Date operations (validation, conversion, ranges)
├── Markup.h/.cpp             # CMarkup XML library (v11.5)
└── README.md
```

## Class Diagram

```
┌─────────────────────┐
│  BudgetApplication  │ ── Facade
│─────────────────────│
│ - userManager       │───────────────┐
│ - transactionManager│──────┐        │
└─────────────────────┘      │        │
                             ▼        ▼
               ┌──────────────────┐ ┌──────────────┐
               │TransactionManager│ │  UserManager  │
               │──────────────────│ │──────────────│
               │ - incomes        │ │ - users      │
               │ - expenses       │ │ - xmlFileUsers│
               │ - xmlFileIncomes │ └──────┬───────┘
               │ - xmlFileExpenses│        │
               └───────┬──┬──────┘        │
                       │  │               │
           ┌───────────┘  └────────┐      │
           ▼                       ▼      ▼
      ┌─────────┐           ┌──────────┐ ┌──────────────┐
      │ Income  │           │ Expense  │ │    User      │
      │─────────│           │──────────│ │──────────────│
      │incomeId │           │expenseId │ │ userId       │
      │userId   │           │userId    │ │ login        │
      │date     │           │date      │ │ password     │
      │item     │           │item      │ │ name         │
      │amount   │           │amount    │ │ surname      │
      └─────────┘           └──────────┘ └──────────────┘

      ┌─────────┐
      │ XMLFile │ ── Base class
      │─────────│
      │fileName │
      └────┬────┘
           │ inherits
     ┌─────┼──────────┐
     ▼     ▼          ▼
┌────────┐┌──────────┐┌───────────┐
│XMLFile ││XMLFile   ││XMLFile    │
│Users   ││Incomes   ││Expenses   │
└────────┘└──────────┘└───────────┘

┌────────────────┐  ┌──────────────┐
│ HelperMethods  │  │ DateMethods  │
│────────────────│  │──────────────│
│ intToString()  │  │ dateToInt()  │
│ readChar()     │  │ intToDate()  │
│ readLine()     │  │ isDateValid()│
└────────────────┘  │ compareDates()│
                    │ dateInRange() │
                    └──────────────┘
```

## How It Works

### Date Handling
Dates are stored as strings in `YYYY-MM-DD` format. For comparisons and sorting, they are converted to integers (`YYYYMMDD`), e.g. `"2026-02-10"` becomes `20260210`. After processing, they are converted back to strings for display and storage.

### ID Assignment
Each new user, income, or expense gets an ID by reading the last ID from the corresponding XML file and adding 1.

### Lazy Initialization
`TransactionManager` is created dynamically (via pointer) only after a user logs in, ensuring transactions are loaded for the correct user.

## XML Data Files

The application creates three XML files automatically:

**users.xml**
```xml
<users>
  <user>
    <userId>1</userId>
    <login>john</login>
    <password>secret123</password>
    <name>John</name>
    <surname>Smith</surname>
  </user>
</users>
```

**incomes.xml**
```xml
<incomes>
  <income>
    <incomeId>1</incomeId>
    <userId>1</userId>
    <date>2026-02-10</date>
    <item>Salary</item>
    <amount>5000.00</amount>
  </income>
</incomes>
```

**expenses.xml**
```xml
<expenses>
  <expense>
    <expenseId>1</expenseId>
    <userId>1</userId>
    <date>2026-02-10</date>
    <item>Groceries</item>
    <amount>150.50</amount>
  </expense>
</expenses>
```

## Build & Run

### Requirements
- C++ compiler (g++ recommended)
- CMarkup library (Markup.h, Markup.cpp) — included in the project

### Compile
```bash
g++ -c main.cpp BudgetApplication.cpp UserManager.cpp TransactionManager.cpp \
    XMLFile.cpp XMLFileUsers.cpp XMLFileIncomes.cpp XMLFileExpenses.cpp \
    User.cpp Income.cpp Expense.cpp HelperMethods.cpp DateMethods.cpp Markup.cpp

g++ -o budget_app main.o BudgetApplication.o UserManager.o TransactionManager.o \
    XMLFile.o XMLFileUsers.o XMLFileIncomes.o XMLFileExpenses.o \
    User.o Income.o Expense.o HelperMethods.o DateMethods.o Markup.o
```

### Run
```bash
./budget_app
```

## Menu

```
>>> MAIN MENU <<<
1. Registration
2. Login
9. Exit

>>> USER MENU <<<
---------------------------
1. Add income
2. Add expense
3. Current month balance
4. Previous month balance
5. Custom period balance
---------------------------
6. Change password
7. Logout
---------------------------
```

## Technologies

- **Language:** C++
- **XML Library:** CMarkup v11.5
- **Standard Libraries:** iostream, vector, fstream, sstream, ctime, iomanip, algorithm
