#include "budget.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;

// Basic input helpers keep invalid keyboard input from stopping the program.
int readInt(string message) {
    string line;
    int value;
    while (true) {
        cout << message;
        getline(cin, line);
        stringstream input(line);
        string extra;
        if (input >> value && !(input >> extra)) return value;
        cout << "Please enter a whole number.\n";
    }
}

double readAmount(string message) {
    string line;
    double value;
    while (true) {
        cout << message;
        getline(cin, line);
        stringstream input(line);
        string extra;
        if (input >> value && !(input >> extra) && value >= 0 && value <= 1000000000)
            return value;
        cout << "Please enter a valid amount (zero or higher).\n";
    }
}

string readText(string message) {
    string value;
    do {
        cout << message;
        getline(cin, value);
        if (value.empty() || value.find(',') != string::npos)
            cout << "Please enter text without commas.\n";
    } while (value.empty() || value.find(',') != string::npos);
    return value;
}

// Ask before changing saved information. Only Y or N is needed.
bool confirmAction(string message) {
    char answer;
    while (true) {
        cout << message << " (Y/N): ";
        cin >> answer;
        if (answer == 'Y' || answer == 'y') return true;
        if (answer == 'N' || answer == 'n') return false;
        cout << "Please enter Y or N.\n";
    }
}

// CSV fields are separated by commas. Project inputs cannot contain commas.
string getField(string line, int fieldNumber) {
    int start = 0;
    for (int i = 0; i < fieldNumber; i++) {
        start = line.find(',', start);
        if (start == (int)string::npos) return "";
        start++;
    }
    int finish = line.find(',', start);
    if (finish == (int)string::npos) finish = line.length();
    return line.substr(start, finish - start);
}

bool toNumber(string text, double &number) {
    stringstream input(text);
    string extra;
    if (!(input >> number)) return false;
    return !(input >> extra);
}

int loadExpenses(string users[], string names[], double amounts[]) {
    ifstream file("expenses.csv");
    string line;
    int count = 0;
    if (!file) return 0;
    getline(file, line); // Skip the CSV heading.
    while (getline(file, line) && count < MAX_FILE_RECORDS) {
        double amount;
        if (toNumber(getField(line, 2), amount)) {
            users[count] = getField(line, 0);
            names[count] = getField(line, 1);
            amounts[count] = amount;
            count++;
        }
    }
    return count;
}

bool saveExpenses(string users[], string names[], double amounts[], int count) {
    ofstream file("expenses.csv");
    if (!file) return false;
    file << fixed << setprecision(2);
    file << "Username,Expense,Amount\n";
    for (int i = 0; i < count; i++)
        file << users[i] << "," << names[i] << "," << amounts[i] << "\n";
    return file.good();
}

int findExpense(string user, string users[], string names[], double amounts[], int count) {
    int shown = 0;
    cout << "\n--- YOUR EXPENSES ---\n" << fixed << setprecision(2);
    for (int i = 0; i < count; i++) {
        if (users[i] == user)
            cout << ++shown << ". " << names[i] << " - PHP " << amounts[i] << "\n";
    }
    if (shown == 0) {
        cout << "No expenses recorded yet.\n";
        return -1;
    }
    int selected = readInt("Enter expense number (0 to cancel): ");
    if (selected == 0) return -1;
    if (selected < 1 || selected > shown) {
        cout << "Invalid expense number.\n";
        return -1;
    }
    shown = 0;
    for (int i = 0; i < count; i++)
        if (users[i] == user && ++shown == selected) return i;
    return -1;
}

bool registerAccount() {
    string user, password, line;
    cout << "\n--- REGISTER ACCOUNT ---\n";
    user = readText("Create username (no spaces or commas): ");
    password = readText("Create password (no spaces or commas): ");
    if (user.find(' ') != string::npos || password.find(' ') != string::npos) {
        cout << "Username and password cannot contain spaces.\n";
        return false;
    }
    ifstream check("accounts.csv");
    getline(check, line);
    while (getline(check, line)) {
        if (getField(line, 0) == user) {
            cout << "That username is already registered.\n";
            return false;
        }
    }
    check.close();
    ofstream file("accounts.csv", ios::app);
    if (!file) { cout << "Cannot open accounts.csv.\n"; return false; }
    if (file.tellp() == 0) file << "Username,Password\n";
    file << user << "," << password << "\n";
    cout << "Account registered successfully.\n";
    return true;
}

bool loginAccount(string &username) {
    string user, password, line;
    cout << "\n--- LOGIN ---\n";
    user = readText("Username: ");
    password = readText("Password: ");
    ifstream file("accounts.csv");
    getline(file, line);
    while (getline(file, line)) {
        if (getField(line, 0) == user && getField(line, 1) == password) {
            username = user;
            cout << "Login successful. Welcome, " << username << "!\n";
            return true;
        }
    }
    cout << "Incorrect username or password.\n";
    return false;
}

double getAllowance(string user) {
    ifstream file("allowances.csv");
    string line;
    getline(file, line);
    while (getline(file, line)) {
        double amount;
        if (getField(line, 0) == user && toNumber(getField(line, 1), amount)) return amount;
    }
    return 0;
}

void setWeeklyAllowance(string user) {
    string users[MAX_FILE_RECORDS], line;
    double amounts[MAX_FILE_RECORDS];
    int count = 0;
    double amount = readAmount("Enter weekly allowance (PHP): ");
    if (amount <= 0) { cout << "Allowance must be greater than zero.\n"; return; }
    cout << fixed << setprecision(2);
    cout << "New weekly allowance: PHP " << amount << "\n";
    if (!confirmAction("Save this weekly allowance?")) {
        cout << "Allowance was not changed.\n";
        return;
    }
    ifstream input("allowances.csv");
    getline(input, line);
    while (getline(input, line) && count < MAX_FILE_RECORDS) {
        double oldAmount;
        if (toNumber(getField(line, 1), oldAmount)) {
            users[count] = getField(line, 0);
            amounts[count] = oldAmount;
            if (users[count] == user) amounts[count] = amount;
            count++;
        }
    }
    bool found = false;
    for (int i = 0; i < count; i++) if (users[i] == user) found = true;
    if (!found && count < MAX_FILE_RECORDS) {
        users[count] = user;
        amounts[count++] = amount;
    }
    ofstream output("allowances.csv");
    if (!output) { cout << "Could not save allowance.\n"; return; }
    output << fixed << setprecision(2);
    output << "Username,Allowance\n";
    for (int i = 0; i < count; i++) output << users[i] << "," << amounts[i] << "\n";
    cout << "Weekly allowance saved.\n";
}

void addExtraMoney(string user) {
    string source = readText("Source of extra money: ");
    double amount = readAmount("Amount received (PHP): ");
    if (amount <= 0) { cout << "Amount must be greater than zero.\n"; return; }
    cout << fixed << setprecision(2) << "Add PHP " << amount << " from " << source << "?\n";
    if (!confirmAction("Confirm adding extra money?")) {
        cout << "Extra money was not added.\n";
        return;
    }
    ofstream file("extra_money.csv", ios::app);
    if (!file) { cout << "Could not save extra money.\n"; return; }
    if (file.tellp() == 0) file << "Username,Source,Amount\n";
    file << fixed << setprecision(2);
    file << user << "," << source << "," << amount << "\n";
    cout << "Extra money recorded.\n";
}

void saveNewExpense(string user, string name, double amount) {
    string users[MAX_FILE_RECORDS], names[MAX_FILE_RECORDS];
    double amounts[MAX_FILE_RECORDS];
    int count = loadExpenses(users, names, amounts), mine = 0;
    for (int i = 0; i < count; i++) if (users[i] == user) mine++;
    if (mine >= MAX_RECORDS) {
        cout << "You reached the 100-expense limit. Delete an expense to add another.\n";
        return;
    }
    if (count >= MAX_FILE_RECORDS) { cout << "Expense file is full.\n"; return; }
    cout << fixed << setprecision(2) << "Expense: " << name << " - PHP " << amount << "\n";
    if (!confirmAction("Add this expense?")) {
        cout << "Expense was not added.\n";
        return;
    }
    ofstream file("expenses.csv", ios::app);
    if (!file) { cout << "Could not save expense.\n"; return; }
    if (file.tellp() == 0) file << "Username,Expense,Amount\n";
    file << fixed << setprecision(2);
    file << user << "," << name << "," << amount << "\n";
    cout << "Expense added successfully.\n";
}

void quickExpense(string user) {
    int choice;
    string name;
    double amount;
    cout << "\n--- QUICK EXPENSE ---\n";
    cout << "1. Jeepney Fare - PHP 15\n2. Batchoy - PHP 80\n";
    cout << "3. Printing - PHP 5\n4. Cancel\n";
    choice = readInt("Choose an expense: ");
    switch (choice) {
        case 1: name = "Jeepney Fare"; amount = 15; break;
        case 2: name = "Batchoy"; amount = 80; break;
        case 3: name = "Printing"; amount = 5; break;
        case 4: cout << "Cancelled.\n"; return;
        default: cout << "Invalid choice.\n"; return;
    }
    saveNewExpense(user, name, amount);
}

void customExpense(string user) {
    string name = readText("Enter expense name: ");
    double amount = readAmount("Enter amount (PHP): ");
    if (amount <= 0) { cout << "Amount must be greater than zero.\n"; return; }
    saveNewExpense(user, name, amount);
}

void viewExpenses(string user) {
    string users[MAX_FILE_RECORDS], names[MAX_FILE_RECORDS];
    double amounts[MAX_FILE_RECORDS], total = 0;
    int count = loadExpenses(users, names, amounts), shown = 0;
    cout << "\n--- YOUR EXPENSES ---\n" << fixed << setprecision(2);
    for (int i = 0; i < count; i++) if (users[i] == user) {
        cout << ++shown << ". " << names[i] << " - PHP " << amounts[i] << "\n";
        total += amounts[i];
    }
    if (shown == 0) cout << "No expenses recorded yet.\n";
    else cout << "Total expenses: PHP " << total << "\n";
}

void updateExpense(string user) {
    string users[MAX_FILE_RECORDS], names[MAX_FILE_RECORDS];
    double amounts[MAX_FILE_RECORDS];
    int count = loadExpenses(users, names, amounts);
    int target = findExpense(user, users, names, amounts, count);
    if (target < 0) return;
    cout << "Selected: " << names[target] << " - PHP " << amounts[target] << "\n";
    string newName = readText("Enter new expense name: ");
    double newAmount = readAmount("Enter new amount (PHP): ");
    if (newAmount <= 0) { cout << "Amount must be greater than zero.\n"; return; }
    cout << "\nNew details: " << newName << " - PHP " << fixed << setprecision(2) << newAmount << "\n";
    if (!confirmAction("Save these changes?")) {
        cout << "Expense was not changed.\n";
        return;
    }
    names[target] = newName;
    amounts[target] = newAmount;
    if (saveExpenses(users, names, amounts, count)) cout << "Expense name and amount updated.\n";
    else cout << "Could not update expenses.csv.\n";
}

void deleteExpense(string user) {
    string users[MAX_FILE_RECORDS], names[MAX_FILE_RECORDS];
    double amounts[MAX_FILE_RECORDS];
    int count = loadExpenses(users, names, amounts);
    int target = findExpense(user, users, names, amounts, count);
    if (target < 0) return;
    cout << "Delete " << names[target] << " - PHP " << fixed << setprecision(2) << amounts[target] << "?\n";
    if (!confirmAction("Are you sure you want to delete this expense?")) {
        cout << "Expense was not deleted.\n";
        return;
    }
    for (int i = target; i < count - 1; i++) {
        users[i] = users[i + 1];
        names[i] = names[i + 1];
        amounts[i] = amounts[i + 1];
    }
    count--;
    if (saveExpenses(users, names, amounts, count)) cout << "Expense deleted.\n";
    else cout << "Could not delete expense from expenses.csv.\n";
}

void budgetSummary(string user) {
    string users[MAX_FILE_RECORDS], names[MAX_FILE_RECORDS], line;
    double amounts[MAX_FILE_RECORDS], spent = 0, extra = 0;
    int count = loadExpenses(users, names, amounts);
    for (int i = 0; i < count; i++) if (users[i] == user) spent += amounts[i];
    ifstream file("extra_money.csv");
    getline(file, line);
    while (getline(file, line)) {
        double amount;
        if (getField(line, 0) == user && toNumber(getField(line, 2), amount)) extra += amount;
    }
    double allowance = getAllowance(user);
    cout << fixed << setprecision(2);
    cout << "\n========== BUDGET SUMMARY ==========\n";
    cout << "Weekly allowance: PHP " << allowance << "\n";
    cout << "Extra money:      PHP " << extra << "\n";
    cout << "Total expenses:   PHP " << spent << "\n";
    cout << "Money remaining:  PHP " << allowance + extra - spent << "\n";
}
