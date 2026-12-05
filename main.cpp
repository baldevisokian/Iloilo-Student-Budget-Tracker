#include <iostream>
#include <limits>
#include "budget.h"
using namespace std;

// Main menu: users can register, log in, or close the program.
int main() {
    int choice;
    string username;
    bool exitProgram = false;

    while (!exitProgram) {
        cout << "\n====================================\n";
        cout << "      ILOILO STUDENT BUDGET TRACKER\n";
        cout << "====================================\n";
        cout << "1. Register Account\n2. Login\n3. Exit\n";
        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1:
                registerAccount();
                break;
            case 2:
                if (loginAccount(username)) {
                    bool logout = false;
                    while (!logout && !exitProgram) {
                        cout << "\n========== BUDGET MENU ==========\n";
                        cout << "Logged in as: " << username << "\n";
                        cout << "1. Set Weekly Allowance\n";
                        cout << "2. Add Extra Money\n";
                        cout << "3. Quick Expense\n4. Custom Expense\n";
                        cout << "5. View Expenses\n6. Update Expense\n";
                        cout << "7. Delete Expense\n8. Budget Summary\n";
                        cout << "9. Logout\n10. Exit Program\n";
                        choice = readInt("Choose an option: ");

                        switch (choice) {
                            case 1: setWeeklyAllowance(username); break;
                            case 2: addExtraMoney(username); break;
                            case 3: quickExpense(username); break;
                            case 4: customExpense(username); break;
                            case 5: viewExpenses(username); break;
                            case 6: updateExpense(username); break;
                            case 7: deleteExpense(username); break;
                            case 8: budgetSummary(username); break;
                            case 9:
                                if (confirmAction("Are you sure you want to log out?")) {
                                    logout = true;
                                    cout << "Logged out.\n";
                                }
                                break;
                            case 10:
                                if (confirmAction("Are you sure you want to exit the program?")) {
                                    logout = true;
                                    exitProgram = true;
                                }
                                break;
                            default: cout << "Invalid choice. Select 1 to 10.\n";
                        }
                    }
                }
                break;
            case 3:
                if (confirmAction("Are you sure you want to exit the program?"))
                    exitProgram = true;
                break;
            default:
                cout << "Invalid choice. Select 1, 2, or 3.\n";
        }
    }

    cout << "Thank you for using the Student Budget Tracker!\n";
    return 0;
}
