#pragma once

#include <string>
#include <vector>

#include "expense.h"

namespace ExpensesApp {

class ExpensesFileReader {
    public:
        explicit ExpensesFileReader();
        
        /**
         * readFile(filePath): read the file in filePath. Skips the first line that should be the header of the columns!
         * returns std::vector<Expense> with all the Expenses created from reading the lines in filePath
         * filePath: path to the file to read
         * throws std::range_error if the file in filePath contains a line with less than 4 ';' columns
         */
        std::vector<Expense> readFile(const std::string filePath) const;

    private:

};

}
