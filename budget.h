#ifndef BUDGET_H
#define BUDGET_H

#include <string>
using namespace std;

const int MAX_RECORDS = 100;       // Expense limit for one account.
const int MAX_FILE_RECORDS = 2000; // Storage space for all accounts combined.

int readInt(string message);
bool confirmAction(string message);
double readAmount(string message);
string readText(string message);
bool registerAccount();
bool loginAccount(string &username);
void setWeeklyAllowance(string username);
void addExtraMoney(string username);
void quickExpense(string username);
void customExpense(string username);
void viewExpenses(string username);
void updateExpense(string username);
void deleteExpense(string username);
void budgetSummary(string username);

#endif
