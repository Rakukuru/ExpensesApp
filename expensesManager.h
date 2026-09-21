#pragma once

#include "expensesFileReader.h"
#include "expensesFileWriter.h"

#include <memory>
#include <string>
#include <vector>

namespace ExpensesApp {

class ExpensesManager {

public:
    explicit ExpensesManager();
    std::vector<Expense> readExpenses(int& month, int& year) const;
    void writeCurrentExpense(float amout, std::set<ExpenseType> types, std::string description) const;
    void writeOldExpense(float amount, std::set<ExpenseType> types, std::string description, int& month, int& year) const;

    //static: makes it shared across all instances of ExpensesManager. Const: value cannot be modified 
    //Thus it has to be accessed like ExpensesManager::FILE_NAME_CLASS, instead of expensesManagerInstace.FILE_NAME_CLASS
    static const std::string FILE_NAME_CLASS;
    const std::string getFileName(const ExpensesApp::Expense& expense) const; 
    //First const: return type. the returned string is const and callers cant modify it. not really useful for a temporary return value... but doing it here on pourpose :)
    //Second const: parameter. (+ Expense&). Avoid copying the whole Expense object. Promises not to modify it.
    //Third const: const on member function. Method allowed to be called in const ExpensesManager and promises no changes in *this
    const std::string getFilePath(const ExpensesApp::Expense& expense) const; 
    const std::string getFilePath(const int& month, const int& year) const; 

private:
    std::unique_ptr<ExpensesFileReader> fileReader_;
    std::unique_ptr<ExpensesFileWriter> fileWriter_;
    //Pointers > Raw ownership
    //Posible pointers:
    // -> unique_ptr: manages another object via a pointer and disposes of that object when the unique_ptr goes out of scope. 
    // -> shared_ptr: shared ownership of an object through a pointer. The object is disposed when either last remaining shared_ptr 
    // owning object is destroyed or their ptr is reasigned (with = o reset())
    // -> weak_ptr: ("weak") reference to an object that is managed by std::shared_ptr. must be converted to std::shared_ptr in order to access it. 
    // std::weak_ptr models temporary ownership: when an object needs to be accessed only if it exists, and it may be deleted at any time by someone else.
    int currentMonth_;
    int currentYear_;
};

} // namespace ExpensesApp

