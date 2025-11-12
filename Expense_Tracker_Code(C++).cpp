#include <iostream>
#include <vector>
#include <map>
#include <iomanip>
#include <fstream>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;
// Expense base class: encapsulates date, category, amount data
class Expense {
protected:
 string date; // Expense date in YYYY-MM-DD format
 string category; // Expense category (Food, Rent, Transport, 
etc.)
 double amount; // Expense amount (positive value)
public:
 // Constructor with default values for easier object creation
 Expense(const string& d = "", const string& c = "", double a = 
0.0)
 : date(d), category(c), amount(a) {}
 // Virtual destructor for safe polymorphic deletion
 virtual ~Expense() {}
 // Display this expense in a tabular row
 virtual void display() const {
 cout << setw(12) << date << setw(15) << category << setw(10)
 << fixed << setprecision(2) << amount << endl;
 }
 // Getter: monetary amount
 double getAmount() const { return amount; }
 // Getter: full date in string
 string getDate() const { return date; }
 // Getter: extract YYYY-MM for monthly summaries
 string getMonth() const { return date.substr(0, 7); }
 // Getter: expense category
 string getCategory() const { return category; }
};
// Tracker class: manages multiple expenses and reporting
class ExpenseTracker {
 vector<Expense*> records; // Dynamic collection of pointers
public:
 // Destructor cleans up expense records to avoid memory leaks
 ~ExpenseTracker() {
 for (auto ex : records)
 delete ex;
 }
 // Add a new expense (ownership taken)
 void addExpense(Expense* exp) {
 records.push_back(exp);
 }
 // Display all expenses in a formatted table
 void showAll() const {
 cout << setw(12) << "Date"
 << setw(15) << "Category"
 << setw(10) << "Amount" << endl;
 cout << "---------------------------------------------" << 
endl;
 for (const auto& exp : records)
 exp->display();
 }
 // Summarize monthly expenses by category using ASCII bar chart
 void showBarChartByMonth(const string& month) const {
 map<string, double> catSum;
 for (const auto& exp : records) {
 if (exp->getMonth() == month)
 catSum[exp->getCategory()] += exp->getAmount();
 }
 if (catSum.empty()) {
 cout << "No expense data for month " << month << endl;
 return;
 }
 cout << "\nExpense Bar Chart for " << month << "\n";
 for (const auto& [cat, total] : catSum) {
 cout << setw(15) << left << cat << "| ";
 int bars = int(total / 50); // scale: each # = $50 or 
INR 50
 for (int i = 0; i < bars; ++i) cout << "#";
 cout << " (" << fixed << setprecision(2) << total << 
")\n";
 }
 cout << endl;
 }
 // Save all expenses to file in CSV format
 void saveToFile(const string& filename) const {
 ofstream ofs(filename);
 for (const auto& exp : records)
 ofs << exp->getDate() << "," << exp->getCategory()
 << "," << exp->getAmount() << "\n";
 ofs.close();
 }
 // Load additional expenses from file
 void loadFromFile(const string& filename) {
 ifstream ifs(filename);
 string date, category, amountStr;
 double amount = 0.0;
 while (getline(ifs, date, ',')) {
 if (!getline(ifs, category, ',')) break;
 if (!getline(ifs, amountStr)) break;
 try {
 amount = stod(amountStr);
 } catch (...) {
 amount = 0.0; // fallback on error
 }
 addExpense(new Expense(date, category, amount));
 }
 ifs.close();
 }
};
// Menu display helper
void menu() {
 cout << "-------------------------------\n";
 cout << " Expense Tracker Menu \n";
 cout << "-------------------------------\n";
 cout << "1. Add Expense\n";
 cout << "2. Show All Expenses\n";
 cout << "3. Show Bar Chart (Monthly)\n";
 cout << "4. Save Expenses to File\n";
 cout << "5. Load Expenses from File\n";
 cout << "6. Exit\n";
 cout << "-------------------------------\n";
 cout << "Enter your choice (1-6): ";
}
// Get a validated menu option
int getValidatedChoice(int minOption, int maxOption) {
 int choice;
 while (true) {
 if (cin >> choice && choice >= minOption && choice <= 
maxOption) {
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 return choice;
 } else {
 cout << "Invalid input. Please enter a number between "
<< minOption << " and " << maxOption << ": ";
 cin.clear();
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 }
 }
}
// Get a valid positive double for amount
double getValidatedAmount() {
 double amount;
 while (true) {
 cout << "Enter amount (positive number, e.g., 150.75): ";
 if (cin >> amount && amount >= 0) {
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 return amount;
 } else {
 cout << "Invalid input. Please enter a positive 
number.\n";
 cin.clear();
 cin.ignore(numeric_limits<streamsize>::max(), '\n');
 }
 }
}
// Get any non-empty string input
string getNonEmptyInput(const string& prompt) {
 string input;
 while (true) {
 cout << prompt;
 getline(cin, input);
 if (!input.empty())
 return input;
 cout << "Input cannot be empty. Please try again.\n";
 }
}
// Main driver/program loop
int main() {
 ExpenseTracker tracker;
 cout << "Welcome to the Expense Tracker!\n";
 while (true) {
 menu();
 int choice = getValidatedChoice(1,6);
 if (choice == 1) {
 // Input details for a new expense
 cout << "\nAdd New Expense:\n";
 string date = getNonEmptyInput("Enter date (format YYYY-
MM-DD, e.g., 2025-11-06): ");
 string category = getNonEmptyInput("Enter expense 
category (e.g., Food, Rent, Transport): ");
 double amount = getValidatedAmount();
 tracker.addExpense(new Expense(date, category, amount));
 cout << "Expense added successfully!\n\n";
 }
 else if (choice == 2) {
 cout << "\nYour Expenses:\n";
 tracker.showAll();
 cout << endl;
 }
 else if (choice == 3) {
 string month = getNonEmptyInput("\nEnter month to 
display bar chart (format YYYY-MM, e.g., 2025-11): ");
 tracker.showBarChartByMonth(month);
 }
 else if (choice == 4) {
 tracker.saveToFile("expenses.csv");
 cout << "\nExpenses saved to 'expenses.csv'.\n\n";
 }
 else if (choice == 5) {
 tracker.loadFromFile("expenses.csv");
 cout << "\nExpenses loaded from 'expenses.csv'.\n\n";
 }
 else if (choice == 6) {
 cout << "Thank you for using Expense Tracker. 
Goodbye!\n";
 break;
 }
 }
 return 0;
}
