#pragma once

#include <string>
#include <vector>

#include "expense.h"

namespace ExpensesApp {

class ExpensesFileReader {
public:
    explicit ExpensesFileReader();
    std::vector<Expense> readFile(const std::string filePath) const;

private:

};

} // namespace ExpensesApp
