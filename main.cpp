#include <iostream>
#include <set>
#include "expensesAppConsole.cpp"

int main() {
/*     ExpensesApp::ExpensesManager manager;

    ExpensesApp::Expense lunch{
        1250,
        "Lunch with team",
        { ExpensesApp::ExpenseType::Food, ExpensesApp::ExpenseType::Travel }
    };
    std::cout << "Amount: " << lunch.amountStr() << '\n';
    std::cout << "Description: " << lunch.description() << '\n';
    std::cout << "Date: " << lunch.date() << '\n';

    for (const auto& type : lunch.types()) {
        std::cout << "Type: " << ExpensesApp::Expense::toString(type) << '\n';
    }*/

    std::cout << "Welcome to the ExpensesApp!" << std::endl; 
    ExpensesApp::ExpensesAppConsole console;
    console.showHelp();
    console.runConsoleLoop();

    return 0;
}
