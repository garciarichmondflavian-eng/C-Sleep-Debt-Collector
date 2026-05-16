#include <iostream>
#include <string>
#include <vector>
#include <stack>
 
using namespace std;
 
struct SleepEntry {
    string date;
    double hours;
};
 
vector<SleepEntry> sleepLog;
stack<SleepEntry> undoStack;
 
void showAdvantages() {
    cout << "\n  Good job! Here are the advantages of getting enough sleep:\n";
    cout << "  - Improves memory and concentration\n";
    cout << "  - Boosts immune system\n";
    cout << "  - Reduces stress and anxiety\n";
    cout << "  - Helps maintain a healthy weight\n";
    cout << "  - Lowers risk of heart disease\n";
    cout << "  - Improves mood and mental health\n";
}
 
void showDisadvantages() {
    cout << "\n  Warning! Here are the disadvantages of lack of sleep:\n";
    cout << "  - Poor memory and difficulty focusing\n";
    cout << "  - Weakened immune system\n";
    cout << "  - Increased stress and anxiety\n";
    cout << "  - Higher risk of weight gain\n";
    cout << "  - Raises risk of heart disease\n";
    cout << "  - Causes mood swings and irritability\n";
}
 
void logSleep() {
    SleepEntry entry;
    cout << "\nEnter the date ( YYYY-MM-DD ): ";
    cin >> entry.date;
    cout << "Enter hours slept: ";
    cin >> entry.hours;
 
    sleepLog.push_back(entry);
    undoStack.push(entry);
 
    double debt = 8.0 - entry.hours;
 
    cout << "\nLogged: " << entry.date << " -> " << entry.hours << "h\n";
 
    if (entry.hours >= 8.0) {
        cout << "Status: You met the recommended 8 hours of sleep!\n";
        showAdvantages();
    } else {
        cout << "Status: You have a sleep debt of " << debt << "h\n";
        showDisadvantages();
    }
}
 
void viewLogs() {
    if (sleepLog.empty()) {
        cout << "\nNo entries yet.\n";
        return;
    }
 
    cout << "\n--- Sleep Log ---\n";
    double totalDebt = 0;
    for (auto& e : sleepLog) {
        double debt = 8.0 - e.hours;
        totalDebt += debt;
        cout << e.date << " | " << e.hours << "h | ";
        if (debt <= 0)
            cout << "Surplus: " << -debt << "h\n";
        else
            cout << "Debt: " << debt << "h\n";
    }
 
    cout << "\nTotal sleep debt: ";
    if (totalDebt > 0)
        cout << totalDebt << "h owed\n";
    else
        cout << -totalDebt << "h surplus\n";
}
 
void undoLast() {
    if (undoStack.empty()) {
        cout << "\nNothing to undo.\n";
        return;
    }
 
    SleepEntry last = undoStack.top();
    undoStack.pop();
    sleepLog.pop_back();
 
    cout << "\nRemoved entry: " << last.date << " -> " << last.hours << "h\n";
}
 
int main() {
    int choice;
 
    cout << "=== Sleep Debt Collector ===\n";
    cout << "Recommended sleep: 8 hours\n";
 
    while (true) {
        cout << "\n1. Log Sleep\n";
        cout << "2. View Logs\n";
        cout << "3. Undo Last\n";
        cout << "0. Exit\n";
        cout << "Choose (0-3): ";
        cin >> choice;
 
        if      (choice == 1) logSleep();
        else if (choice == 2) viewLogs();
        else if (choice == 3) undoLast();
        else if (choice == 0) { cout << "Goodbye!\n"; break; }
        else cout << "Invalid option.\n";
    }
 
    return 0;
}
 