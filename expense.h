#pragma once
// pragma once: ensure this file is only included once
#include <cstdint>
#include <initializer_list>
#include <set>
#include <string>
#include <ctime>

#include "include/helperFunctions.h"

namespace ExpensesApp {

enum class ExpenseType {
    Subscription,
    Entertainment,
    Gadgets,
    Clothes,
    Food,
    Restaurants,
    Travel,
    Other
};

class Expense {
public:
    //This initializer accepts a brace enclosed list. Ex:  Expense expense(1500, "Cinema popcorn", {ExpenseType::Food, ExpenseType::Entertainment});
    Expense(std::int64_t amountCents, std::string description, std::initializer_list<ExpenseType> types = {}, std::time_t timestamp = std::time(nullptr));
    //This initializer accept an existing ExpenseType set
    Expense(std::int64_t amountCents, std::string description, const std::set<ExpenseType>& types, std::time_t timestamp = std::time(nullptr));
    
    //[[nodiscard("Custom message")]]: Warns the compiler when the user tries to simply call the function
    //and not store the value
    //noexcept: indicates this functions will not throw exceptions
    [[nodiscard]] std::int64_t amountCents() const noexcept;
    [[nodiscard]] std::string amountStr() const noexcept;
    [[nodiscard]] const std::string& description() const noexcept;
    [[nodiscard]] const std::time_t& timestamp() const noexcept;
    [[nodiscard]] std::string date() const;
    [[nodiscard]] std::string month() const;
    [[nodiscard]] std::string year() const;

    [[nodiscard]] const std::set<ExpenseType>& types() const noexcept;
    [[nodiscard]] const std::string typesStringList() const noexcept;

    [[nodiscard]] bool hasType(ExpenseType type) const noexcept;

    //--- Helper functions ---//

    // Convert ExpenseType to it's equivalent string with first char being Uppercase.
    [[nodiscard]] static std::string toString(ExpenseType type);

    // Convert string to ExpenseType while ignoring Uppercase
    [[nodiscard]] static ExpenseType fromString(const std::string& text);

    // Transforms a string of "," separated expensetypes and ignoring their uppercase, into a set of unique ExpenseTypes
    // Throws std::invalid_argument if it cannot transform one of the string into an expenseType
    [[nodiscard]] static std::set<ExpenseType> typesFromString(const std::string& text);

private:
    //For amountCents, int64_t forces the value to be 64 bits. Long may be 32 bits in 32bit systems...
    //You can also use long long
    std::int64_t amountCents_;
    std::string description_;
    std::set<ExpenseType> types_;
    std::time_t timestamp_;

};

} // namespace ExpensesApp
