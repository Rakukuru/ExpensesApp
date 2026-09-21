#include "expense.h"

#include <stdexcept>
#include <sstream>
#include <string>
#include <utility>
#include <iomanip> //setprecision

namespace ExpensesApp {

Expense::Expense(std::int64_t amountCents, std::string description, std::initializer_list<ExpenseType> types, std::time_t timestamp)
    : amountCents_(amountCents), description_(std::move(description)), types_(types), timestamp_(std::move(timestamp)) {
    if (amountCents_ < 0) {
        throw std::invalid_argument("Expense amount cannot be negative.");
    }
    if (description_.empty()) {
        throw std::invalid_argument("Expense description cannot be empty.");
    }
}

Expense::Expense(std::int64_t amountCents, std::string description, const std::set<ExpenseType>& types, std::time_t timestamp)
    : amountCents_(amountCents), description_(std::move(description)), types_(types), timestamp_(std::move(timestamp)) {
    if (amountCents_ < 0) {
        throw std::invalid_argument("Expense amount cannot be negative.");
    }
    if (description_.empty()) {
        throw std::invalid_argument("Expense description cannot be empty.");
    }
}

std::int64_t Expense::amountCents() const noexcept {
    return amountCents_;
}

std::string Expense::amountStr() const noexcept {
    float decimalVal = (float)amountCents_/100;
    std::stringstream stream;
    stream << std::fixed << std::setprecision(2) << decimalVal;
    return stream.str();
}

const std::string& Expense::description() const noexcept {
    return description_;
}

const std::time_t& Expense::timestamp() const noexcept {
    return timestamp_;
}

std::string Expense::date() const {
    return HelperFunctions::HumanReadableTimestamp(timestamp_);
}

std::string Expense::month() const {
    struct tm datetime = *std::localtime(&timestamp_);
    std::stringstream ss;
    ss << std::setw(2) << std::setfill('0') << datetime.tm_mon+1;
    std::string formattedMonth = ss.str();
    return formattedMonth;
}
std::string Expense::year() const {
    struct tm datetime = *std::localtime(&timestamp_);
    std::string formattedYear = std::to_string(1900+datetime.tm_year);
    return formattedYear;
}

const std::set<ExpenseType>& Expense::types() const noexcept {
    return types_;
}

const std::string Expense::typesStringList() const noexcept {
    std::string result = "";
    bool firstType = true;
    for(ExpenseType type : types_){
        if(firstType)firstType = false;
        else result.append(",");
        result.append(Expense::toString(type));
    }
    return result;
}

bool Expense::hasType(ExpenseType type) const noexcept {
    return types_.find(type) != types_.end();
}

std::string Expense::toString(ExpenseType type) {
    switch (type) {
    case ExpenseType::Subscription:
        return "Subscription";
    case ExpenseType::Entertainment:
        return "Entertainment";
    case ExpenseType::Gadgets:
        return "Gadgets";
    case ExpenseType::Clothes:
        return "Clothes";
    case ExpenseType::Food:
        return "Food";
    case ExpenseType::Restaurants:
        return "Restaurants";
    case ExpenseType::Travel:
        return "Travel";
    case ExpenseType::Other:
        return "Other";
    default:
        throw std::invalid_argument("Unknown expense type.");
    }
}

ExpenseType Expense::fromString(const std::string& text) {
    if (HelperFunctions::CaseInsensitiveEquals(text, "Subscription") || HelperFunctions::CaseInsensitiveEquals(text, "s")) {
        return ExpenseType::Subscription;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text, "Entertainment") || HelperFunctions::CaseInsensitiveEquals(text, "e")) {
        return ExpenseType::Entertainment;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text, "Gadgets") || HelperFunctions::CaseInsensitiveEquals(text, "g")) {
        return ExpenseType::Gadgets;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text, "Clothes") || HelperFunctions::CaseInsensitiveEquals(text, "c")) {
        return ExpenseType::Clothes;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text,"Food") || HelperFunctions::CaseInsensitiveEquals(text, "f")) {
        return ExpenseType::Food;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text,"Restaurants") || 
    HelperFunctions::CaseInsensitiveEquals(text,"Restaurant") ||
    HelperFunctions::CaseInsensitiveEquals(text, "r")) {
        return ExpenseType::Restaurants;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text,"Travel") || HelperFunctions::CaseInsensitiveEquals(text, "t")) {
        return ExpenseType::Travel;
    }
    if (HelperFunctions::CaseInsensitiveEquals(text,"Other") || HelperFunctions::CaseInsensitiveEquals(text, "o")) {
        return ExpenseType::Other;
    }
    
    throw std::invalid_argument("Unknown expense type string: " + text);
}

std::set<ExpenseType> Expense::typesFromString(const std::string& text) {
    std::vector<std::string> expv = HelperFunctions::Split(text, ",");
    std::set<ExpenseType> expTypes;
    try{
        for(std::string exp : expv){
            
            expTypes.insert(Expense::fromString(exp));
            
        }
    } catch (std::invalid_argument ex){
        throw ex;
    }
    return expTypes;
}
} // namespace ExpensesApp
