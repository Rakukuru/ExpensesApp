#pragma once

#include <string>
#include <vector>

#include "expense.h"

namespace ExpensesApp {

class ExpensesFileWriter {
    public:
        explicit ExpensesFileWriter();

        /*
         * writeExpense(expense, filePath)
         * Creates a file with the path in filePath if it doesn't exist, and will write a column header line first.
         * Will write the contents of expense like so: AMOUNT (cents); DESCRIPTION; TYPES; TIMESTAMP
         * expense: an informed expense
         * filePath: string with the path to the file to open/create
         * throws std::exception if unable to open/create the file
         */
        void writeExpense(ExpensesApp::Expense expense, std::string filePath);

    private:
        bool fileExists(const std::string filePath);
};

}