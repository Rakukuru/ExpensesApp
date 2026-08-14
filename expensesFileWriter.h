#pragma once

#include <string>
#include <vector>

#include "expense.h"

namespace ExpensesApp {

    class ExpensesFileWriter {
    public:
        explicit ExpensesFileWriter();

        void writeExpense(ExpensesApp::Expense expense, std::string filePath);
    private:
        bool fileExists(const std::string filePath);
    };

}