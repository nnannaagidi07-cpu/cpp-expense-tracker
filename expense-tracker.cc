#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// 1. Struct to group each expense's details
struct Expense {
    string category;
    string description;
    double amount;
};

// 2. Function to load saved expenses from a text file on startup
void loadExpenses(vector<Expense>& list, const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        return; // No saved file yet, start with an empty list
    }

    Expense item;
    while (getline(inFile, item.category)) {
        getline(inFile, item.description);
        inFile >> item.amount;
        inFile.ignore(); // Clear newline character
        list.push_back(item);
    }
    inFile.close();
}

// 3. Function to save all expenses to a text file before exiting
void saveExpenses(const vector<Expense>& list, const string& filename) {
    ofstream outFile(filename);
    for (int i = 0; i < list.size(); i++) {
        outFile << list[i].category << "\n"
                << list[i].description << "\n"
                << list[i].amount << "\n";
    }
    outFile.close();
    cout << "All expenses saved to " << filename << "!\n";
}

// 4. Function to add a new expense
void addExpense(vector<Expense>& list) {
    Expense item;
    cin.ignore();

    cout << "\nEnter category (e.g., Food, Transit, School): ";
    getline(cin, item.category);

    cout << "Enter short description: ";
    getline(cin, item.description);

    cout << "Enter amount ($): ";
    cin >> item.amount;

    list.push_back(item);
    cout << "Added $" << fixed << setprecision(2) << item.amount << " under " << item.category << "!\n";
}

// 5. Function to view all logged expenses
void viewExpenses(const vector<Expense>& list) {
    if (list.empty()) {
        cout << "\nNo expenses logged yet.\n";
        return;
    }

    cout << "\n--- Expense History ---\n";
    for (int i = 0; i < list.size(); i++) {
        cout << i + 1 << ". [" << list[i].category << "] "
             << list[i].description << " - $"
             << fixed << setprecision(2) << list[i].amount << "\n";
    }
}

// 6. Function to calculate total spending and check against a budget
void checkBudget(const vector<Expense>& list, double monthlyLimit) {
    double total = 0.0;
    for (int i = 0; i < list.size(); i++) {
        total += list[i].amount;
    }

    cout << "\nTotal Spent: $" << fixed << setprecision(2) << total << "\n";
    cout << "Monthly Budget: $" << fixed << setprecision(2) << monthlyLimit << "\n";

    if (total > monthlyLimit) {
        cout << "WARNING: You are over budget by $" << (total - monthlyLimit) << "!\n";
    } else {
        cout << "Status: On track! You have $" << (monthlyLimit - total) << " remaining.\n";
    }
}

int main() {
    vector<Expense> expenses;
    string filename = "expenses.txt";
    double monthlyBudget = 500.00; // Default student monthly budget
    int choice = 0;

    // Load any previous expenses automatically
    loadExpenses(expenses, filename);

    while (choice != 4) {
        cout << "\n=== Personal Expense Tracker ===\n";
        cout << "1. Add New Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Check Total & Budget Status\n";
        cout << "4. Save & Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (choice == 1) {
            addExpense(expenses);
        } else if (choice == 2) {
            viewExpenses(expenses);
        } else if (choice == 3) {
            checkBudget(expenses, monthlyBudget);
        } else if (choice == 4) {
            saveExpenses(expenses, filename);
            cout << "Goodbye!\n";
        } else {
            cout << "Invalid option. Please enter 1-4.\n";
        }
    }

    return 0;
}
