#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include <algorithm>
#include "expensesManager.h"
#include "expense.h"

namespace ExpensesApp {

// Class responsible for interacting with the user and getting their input to execute call to the ExpensesManager class
// Since this ExpensesAppConsole is meant to only be used once by main.cpp it's ok to not have a header interface
class ExpensesAppConsole{
    
    public:
    enum class Command {
        Add,
        AddOld,
        Read,
        Total,
        Types,
        Help,
        Unknown
    };

    ExpensesAppConsole() : manager_(std::make_unique<ExpensesManager>()){
        
    }
    std::string trim(const std::string& text) {
        std::size_t first = text.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return "";
        }

        std::size_t last = text.find_last_not_of(" \t\r\n");
        return text.substr(first, last - first + 1);
    }

    std::string lowercase(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return text;
    }

    bool isQuitCommand(const std::string& input) {
        std::string normalized = lowercase(trim(input));
        return normalized == "q" || normalized == "quit" || normalized == "exit";
    }

    Command parseCommand(const std::string& input) {
        std::vector<std::string> si = HelperFunctions::Split(input, " ");
        std::string normalized = lowercase(si[0]);

        if (normalized == "add" || normalized == "a") {
            return Command::Add;
        }
        if (normalized == "addold" || normalized == "ao") {
            return Command::AddOld;
        }
        if (normalized == "read" || normalized == "r") {
            return Command::Read;
        }
        if (normalized == "total" || normalized == "t") {
            return Command::Total;
        }
        if (normalized == "types" || normalized == "type") {
            return Command::Types;
        }
        if (normalized == "help" || normalized == "h") {
            return Command::Help;
        }

        return Command::Unknown;
    }

    void showTypes(){
        std::cout << "Currently supported types: " << std::endl;
        std::cout << "Subscription \\ s" << std::endl;
        std::cout << "Entertainment \\ e" << std::endl;
        std::cout << "Gadgets \\ g" << std::endl;
        std::cout << "Clothes \\ c" << std::endl;
        std::cout << "Food \\ f" << std::endl;
        std::cout << "Restaurants \\ r" << std::endl;
        std::cout << "Travel \\ t"  << std::endl;
        std::cout << "Other \\ o"  << std::endl;
    }

    void showHelp() {
        std::cout << "() --> Optional | [] -> Required\n";
        std::cout << "Commands:\n";
        std::cout << "  add [expense cost] [comma separated expense types] [description] - add a new expense\n";
        std::cout << "  addold [month] (year) [expense cost] [comma separated expense types] [description] - add a new expense\n";
        std::cout << "  read (month) (year) - read expenses. Month and year defaulted to today if not informed\n";
        std::cout << "  total (month) (year) (comma separated expense types) - total sum of expenses. Month and year defaulted to today if not informed. Expense types can be informed to filter\n";
        std::cout << "  types - show list of expense types\n";
        std::cout << "  help  - show this help\n";
        std::cout << "  q/quit/exit - leave the app\n";
    }

    void addExpense(std::string input) {
        std::vector<std::string> si = HelperFunctions::Split(input, " ");
        if(si.size() < 4){
            std::cout << "Not enough input parameters. Usage 'add [expense cost] [comma separated expense types] [description] '\n";
            return;
        }
        try{
            float amount = std::stof(si[1]);
            std::set<ExpenseType> types = Expense::typesFromString(si[2]);
            std::string description;
            for(size_t i=3; i < si.size(); i++){
                if(i > 3) description += " ";
                description += si[i];
            }
            manager_->writeCurrentExpense(amount, types, description);
        } catch (std::invalid_argument ex){
            std::cout << ex.what() << std::endl; //std::endl flushes the output buffer. We received an error so it might be a good time to do so!
            return;
        } catch (std::out_of_range ex2){
            std::cout << ex2.what() << std::endl;
            return;
        }

        std::cout << "Expense added succesfully!\n";
    }

    void addOldExpense(std::string input) {
        std::vector<std::string> si = HelperFunctions::Split(input, " ");
        if(si.size() < 5){
            std::cout << "Not enough input parameters. Usage 'addold [month] (year) [expense cost] [comma separated expense types] [description] '\n";
            return;
        }
        try{
            int month = std::stoi(si[1]);
            int year = 0;
            size_t amountIndex = 2;
            size_t typesIndex = 3;
            size_t descriptionIndex = 4;
            std::set<ExpenseType> types;

            // If the third token is not a valid type list, treat it as the year.
            try {
                types = Expense::typesFromString(si[3]);
            } catch (const std::invalid_argument&) {
                if (si.size() < 6) {
                    throw;
                }
                year = std::stoi(si[2]);
                amountIndex = 3;
                typesIndex = 4;
                descriptionIndex = 5;
            }

            float amount = std::stof(si[amountIndex]);
            if (types.empty()) {
                types = Expense::typesFromString(si[typesIndex]);
            }
            std::string description;
            for(size_t i = descriptionIndex; i < si.size(); i++){
                if(i > descriptionIndex) description += " ";
                description += si[i];
            }
            manager_->writeOldExpense(amount, types, description, month, year);
        } catch (std::invalid_argument ex){
            std::cout << ex.what() << std::endl; //std::endl flushes the output buffer. We received an error so it might be a good time to do so!
            return;
        } catch (std::out_of_range ex2){
            std::cout << ex2.what() << std::endl;
            return;
        }

        std::cout << "Expense added succesfully!\n";
    }

    void totalExpenses(std::string input) {
        std::vector<std::string> si = HelperFunctions::Split(input, " ");
        int month = 0;
        int year = 0;
        std::set<ExpenseType> types;
        if(si.size() >= 2)
            if(HelperFunctions::IsNumeric(si[1])){
                month = std::stoi(si[1]); //month informed
            } else {
                types = Expense::typesFromString(si[1]); //types informed
            }
        if(si.size() >= 3)//year informed
            year = std::stoi(si[2]);
        if(si.size() >= 4)//types informed
            types = Expense::typesFromString(si[3]);
        try{
            std::vector<Expense> expenses = manager_->readExpenses(month, year);
            if (!types.empty()) {
                expenses.erase(std::remove_if(expenses.begin(), expenses.end(),
                        [&types](const Expense& expense) {
                            return !std::any_of(types.begin(), types.end(),
                                [&expense](ExpenseType type) {
                                    return expense.hasType(type);
                                });
                        }),
                    expenses.end());
            }
            if(expenses.size()>0){
                double totalSum = 0;
                std::cout  << "Reading expenses from " << std::to_string(month) << "/" << std::to_string(year) << ":\n"
                << std::left << std::setw(15) << "AMOUNT(eur)"
                << std::setw(30) << "TYPES"
                << std::setw(25) << "DATETIME"
                << "DESCRIPTION\n";
                std::cout << std::string(120, '-') << '\n';
                for(Expense exp : expenses){
                    std::cout << std::setw(15) << exp.amountStr()
                    << std::setw(30) << exp.typesStringList()
                    << std::setw(25) << exp.date() 
                    << exp.description() << "\n"; 
                    totalSum += exp.amountCents();
                }
                if(totalSum > 0){
                    totalSum = totalSum / 100;
                    std::cout << "\n" << "Total expenses: " << std::to_string(totalSum) << std::endl;
                }
            } else {
                std::cout << "No expenses found for: " << std::to_string(month) << "/" << std::to_string(year) << ":\n";
                return;
            }
        } catch (std::exception ex){
            std::cout << ex.what() << std::endl;
            return;
        }
        return;
    }

        void readExpenses(std::string input) {
        std::vector<std::string> si = HelperFunctions::Split(input, " ");
        int month = 0;
        int year = 0;
        if(si.size() >= 2)//month informed
            month = std::stoi(si[1]);
        if(si.size() >= 3)//year informed
            year = std::stoi(si[2]);

        try{
            std::vector<Expense> expenses = manager_->readExpenses(month, year);
            if(expenses.size()>0){
                std::cout  << "Reading expenses from " << std::to_string(month) << "/" << std::to_string(year) << ":\n"
                << std::left << std::setw(15) << "AMOUNT(eur)"
                << std::setw(30) << "TYPES"
                << std::setw(25) << "DATETIME"
                << "DESCRIPTION\n";
                std::cout << std::string(120, '-') << '\n';
                for(Expense exp : expenses)
                    std::cout << std::setw(15) << exp.amountStr()
                    << std::setw(30) << exp.typesStringList()
                    << std::setw(25) << exp.date() 
                    << exp.description() << "\n"; 
            } else {
                std::cout << "No expenses found for: " << std::to_string(month) << "/" << std::to_string(year) << ":\n";
                return;
            }
        } catch (std::exception ex){
            std::cout << ex.what() << std::endl;
            return;
        }
        return;
    }

    void runConsoleLoop() {
        while (true) {
            std::cout << "\n> ";
            std::string input;
            std::getline(std::cin, input);

            if (isQuitCommand(input)) {
                std::cout << "Exiting...\n";
                break;
            }

            Command command = parseCommand(input);

            switch (command) {
            case Command::Add:
                addExpense(input);
                break;
            case Command::AddOld:
                addOldExpense(input);
                break;
            case Command::Read:
                readExpenses(input);
                break;
            case Command::Total:
                totalExpenses(input);
                break;
            case Command::Types:
                showTypes();
                break;
            case Command::Help:
                showHelp();
                break;
            case Command::Unknown:
                std::cout << "Unknown command. Type 'help' for options.\n";
                break;
            }
        }
    }
    private:
        std::unique_ptr<ExpensesManager> manager_;

    };
} // namespace ExpensesApp
