#include "ExpensesFileReader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace ExpensesApp {

    ExpensesFileReader::ExpensesFileReader() {
        
    }

    std::vector<Expense> ExpensesFileReader::readFile(const std::string filePath) const {
        std::ifstream file(filePath);
        std::vector<Expense> expensesVec;

        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filePath);
            return expensesVec;
        }

        std::string line;
        std::getline(file, line); //Skip first line header
        
        while (std::getline(file, line)) {
            std::vector<std::string> values = HelperFunctions::Split(line, ";");
            if(values.size() < 4) throw std::range_error("Malformed line in "+filePath+": "+line);
            int cents = std::stoi(values[0]);
            std::string expensesList = values[2];
            
            Expense newExpense(cents, values[1], Expense::typesFromString(values[2]), HelperFunctions::TimestampFromDateTime(values[3]));
            expensesVec.push_back(newExpense);
        }

        return expensesVec;
    }

} // namespace ExpensesApp
