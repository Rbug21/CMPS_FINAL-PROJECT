#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// ---------------------------------------------
// Struct to store income/expense transactions
// ---------------------------------------------
struct Transaction {
    string type;        // "Income" or "Expense"
    string category;    // Food, Bills, School, etc.
    double amount;
};

// Global vector to store all entries
vector<Transaction> ledger;

// ---------------------------------------------
// Function Declarations
// ---------------------------------------------
void addIncome();
void addExpense();
void viewSummary();
void viewCategoryBreakdown();
void saveToFile();
void loadFromFile();
void menu();

// Helper function
void listCategories();

// ---------------------------------------------
// Add Income
// ---------------------------------------------
void addIncome() {
    Transaction t;
    t.type = "Income";

    cout << "\nEnter amount: $";
    cin >> t.amount;

    // Basic validation
    if (t.amount <= 0) {
        cout << "Invalid amount. Transaction cancelled.\n";
        return;
    }

    t.category = "Income"; // category not needed for income
    ledger.push_back(t);

    cout << "Income added successfully!\n";
}

// ---------------------------------------------
// Add Expense
// ---------------------------------------------
void addExpense() {
    Transaction t;
    t.type = "Expense";

    cout << "\nEnter amount: $";
    cin >> t.amount;

    if (t.amount <= 0) {
        cout << "Invalid amount. Transaction cancelled.\n";
        return;
    }

    cout << "\nChoose a category:\n";
    listCategories();

    int choice;
    cin >> choice;

    switch (choice) {
    case 1: t.category = "Food"; break;
    case 2: t.category = "Bills"; break;
    case 3: t.category = "School"; break;
    case 4: t.category = "Transportation"; break;
    case 5: t.category = "Entertainment"; break;
    case 6: t.category = "Other"; break;
    default:
        cout << "Invalid category. Transaction cancelled.\n";
        return;
    }

    ledger.push_back(t);
    cout << "Expense added successfully!\n";
}

// ---------------------------------------------
// View Total Summary
// ---------------------------------------------
void viewSummary() {
    double incomeTotal = 0, expenseTotal = 0;

    for (auto& t : ledger) {
        if (t.type == "Income")
            incomeTotal += t.amount;
        else
            expenseTotal += t.amount;
    }

    cout << fixed << setprecision(2);
    cout << "\n========== Summary ==========\n";
    cout << "Total Income:  $" << incomeTotal << endl;
    cout << "Total Expenses: $" << expenseTotal << endl;
    cout << "Remaining Balance: $" << incomeTotal - expenseTotal << endl;
    cout << "=============================\n";
}

// ---------------------------------------------
// Category Breakdown
// ---------------------------------------------
void viewCategoryBreakdown() {
    double food = 0, bills = 0, school = 0, transport = 0, entertainment = 0, other = 0;

    for (auto& t : ledger) {
        if (t.type == "Expense") {
            if (t.category == "Food") food += t.amount;
            else if (t.category == "Bills") bills += t.amount;
            else if (t.category == "School") school += t.amount;
            else if (t.category == "Transportation") transport += t.amount;
            else if (t.category == "Entertainment") entertainment += t.amount;
            else if (t.category == "Other") other += t.amount;
        }
    }

    cout << fixed << setprecision(2);
    cout << "\n====== Category Breakdown ======\n";
    cout << "Food:           $" << food << endl;
    cout << "Bills:          $" << bills << endl;
    cout << "School:         $" << school << endl;
    cout << "Transportation: $" << transport << endl;
    cout << "Entertainment:  $" << entertainment << endl;
    cout << "Other:          $" << other << endl;
    cout << "================================\n";
}

// ---------------------------------------------
// Save Ledger to File
// ---------------------------------------------
void saveToFile() {
    ofstream file("budget_data.txt");

    if (!file) {
        cout << "Error: Could not open file.\n";
        return;
    }

    for (auto& t : ledger) {
        file << t.type << "," << t.category << "," << t.amount << "\n";
    }

    cout << "Data saved to budget_data.txt\n";
}

// ---------------------------------------------
// Load Ledger from File
// ---------------------------------------------
void loadFromFile() {
    ifstream file("budget_data.txt");

    if (!file) {
        cout << "No saved data found.\n";
        return;
    }

    ledger.clear(); // wipe existing

    string type, category;
    double amount;

    while (file.good()) {
        getline(file, type, ',');
        getline(file, category, ',');
        file >> amount;
        file.ignore(); // skip newline

        if (!file.fail()) {
            Transaction t{ type, category, amount };
            ledger.push_back(t);
        }
    }

    cout << "Data loaded successfully!\n";
}

// ---------------------------------------------
// Display Category Options
// ---------------------------------------------
void listCategories() {
    cout << "1. Food\n2. Bills\n3. School\n4. Transportation\n5. Entertainment\n6. Other\n";
}

// ---------------------------------------------
// Menu System
// ---------------------------------------------
void menu() {
    int choice;
    do {
        cout << "\n========== Student Budget Tracker ==========\n";
        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Summary\n";
        cout << "4. View Category Breakdown\n";
        cout << "5. Save to File\n";
        cout << "6. Load from File\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
        case 1: addIncome(); break;
        case 2: addExpense(); break;
        case 3: viewSummary(); break;
        case 4: viewCategoryBreakdown(); break;
        case 5: saveToFile(); break;
        case 6: loadFromFile(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

// ---------------------------------------------
// MAIN
// ---------------------------------------------
int main() {
    loadFromFile(); // auto-load previous data
    menu();
    return 0;
}
