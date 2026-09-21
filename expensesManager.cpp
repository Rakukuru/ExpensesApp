#include "expensesManager.h"

#include <memory>
#include <string>
#include <utility>

namespace ExpensesApp {

// static here is redundant since this variable, NAMESPACE wide, is already unique and cannot be initialized multiple times
// static const std::string FILE_NAME_NAMESPACE = "ExpensesApp.csv"; 
        
// constexpr: Declares that the entity value can be evaluated at COMPILE time, thus improving RUN application performance.
// C++14: Also implies const C++17: Also implies inline
// inline: the function/variable is stored in memory and evaluated at COMPILE time. Thus might make the app.exe heavier
// Good for header only functions
constexpr const char* FILE_NAME = "ExpensesApp.csv"; //c++14
constexpr const char* FILE_FOLDER = "savedExpenses\\"; //c++14

// (c++17) string_view: Non-owning read only view of string literals without unnecessary string construction!
/* #include <string_view>  //  C++17 version
constexpr std::string_view FILE_NAME = "ExpensesApp.csv";
constexpr std::string_view FILE_FOLDER = "savedExpenses\\";*/

const std::string ExpensesManager::getFileName(const ExpensesApp::Expense& expense) const {
    // (c++17) FILE_NAME is a string_view is lightweight and doesn't own the data. 
    //We gotta construct it first into a std::string
    return expense.month() + "_" + expense.year() + "_" + FILE_NAME;
}

const std::string ExpensesManager::getFilePath(const ExpensesApp::Expense& expense) const {
    return FILE_FOLDER + getFileName(expense);
}

const std::string ExpensesManager::getFilePath(const int& month, const int& year) const{
    std::stringstream ss;
    ss << std::setw(2) << std::setfill('0') << month;
    return FILE_FOLDER + ss.str() + "_" + std::to_string(year) + "_" + FILE_NAME;
}

ExpensesManager::ExpensesManager()
    : fileReader_(std::make_unique<ExpensesFileReader>()), 
    fileWriter_(std::make_unique<ExpensesFileWriter>()) {
        std::time_t currentTime = std::time(nullptr);
        struct tm datetime = *std::localtime(&currentTime);
        currentMonth_ = datetime.tm_mon + 1; //tm month format starts counting since 0 (how annoying...)
        currentYear_ = 1900 + datetime.tm_year; //tm year format is years since 1900 (really annoying...)
}

/**
 * readExpenses(month, year)
 * return: vector of Expenses that have been saved for the [month] and [year]
 * month: (0-12) number of the month to consult. If 0, month will be overwritten with currentMonth_ value
 * year: number of the year to consult. If 0, year will be overwritten with currentYear_ value
 */
std::vector<Expense> ExpensesManager::readExpenses(int& month, int& year) const {
    if(month == 0)month = currentMonth_;
    if(year == 0)year = currentYear_;
    return fileReader_->readFile(ExpensesManager::getFilePath(month, year));
}

/**
 * writeCurrentExpense(amount, types, description)
 * will create/write a file on the path in the getFilePath function. It will create a line with: amount(in cents); description; comma-separated-types; current-timestamp
 * amount: decimal number of the cost (ex: 1.23)
 * types: a set list of ExpenseTypes
 * description: description of the expense
 */
void ExpensesManager::writeCurrentExpense(float amount, std::set<ExpenseType> types, std::string description) const {
    int centsAmount = static_cast<int>(amount*100); 
    Expense newExpense(centsAmount, description, types);
    fileWriter_->writeExpense(newExpense, ExpensesManager::getFilePath(newExpense));
}

/**
 * writeCurrentExpense(amount, types, description)
 * will create/write a file on the path in the getFilePath function. It will create a line with: amount(in cents); description; comma-separated-types; current-timestamp
 * amount: decimal number of the cost (ex: 1.23)
 * types: a set list of ExpenseTypes
 * description: description of the expense
 */
void ExpensesManager::writeOldExpense(float amount, std::set<ExpenseType> types, std::string description, int& month, int& year) const {
    int centsAmount = static_cast<int>(amount*100); 
    if(month == 0)month = currentMonth_;
    if(year == 0)year = currentYear_;
    struct tm tm{};
    tm.tm_year = year - 1900; // 2020
    tm.tm_mon = month - 1; // February
    tm.tm_mday = 1; // 15th
    tm.tm_hour = 0;
    time_t timestamp = std::mktime(&tm); 

    Expense newExpense(centsAmount, description, types, timestamp);
    fileWriter_->writeExpense(newExpense, ExpensesManager::getFilePath(newExpense));
}

} // namespace ExpensesApp
