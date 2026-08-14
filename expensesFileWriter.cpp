#pragma once

#include "expensesFileWriter.h"

//#include <filesystem> c++17
#include <fstream>
#include <string>

namespace ExpensesApp {

    ExpensesFileWriter::ExpensesFileWriter(){

    }

    bool ExpensesFileWriter::fileExists(const std::string filePath)
    {
        std::ifstream file(filePath);
        return file.good();
    }

    void ExpensesFileWriter::writeExpense(ExpensesApp::Expense expense, std::string filePath){
        if (!fileExists(filePath))
        {
            std::ofstream file(filePath);
            file << "AMOUNT (cents); DESCRIPTION; TYPES; TIMESTAMP\n";
        }

        //std::ios::app: seek to end of stream before each write
        //std::ios::in: open for reading
        //std::ios::out: open for writing
        //std::ios::trunc: discard content of stream when opening
        //std::ios::ate: seek to end of stream when opening
        std::ofstream file(filePath, std::ios::app);
        if (!file)
        {
            // Failed to open/create the file
            throw std::exception("Unable to open/create file");
            return;
        }

        file << expense.amountCents() << ';'
            << expense.description() << ';'
            << expense.typesStringList() << ";"
            << expense.date() << '\n';

        file.close(); // <-- Not really needed. File closed when out of scope

        return;
    }
}