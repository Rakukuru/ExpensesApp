#include <gtest/gtest.h>

#include "../expense.h"
#include "../expensesManager.h"

#pragma region AMOUNT
TEST(ExpenseTest, StoresAmount)
{
    ExpensesApp::Expense expense(2550, "Groceries", { ExpensesApp::ExpenseType::Food });

    EXPECT_EQ(expense.amountCents(), 2550);

    EXPECT_NE(expense.amountStr(), "");
}

TEST(ExpenseTest, RejectsNegativeAmount) {
    EXPECT_THROW(
        {
            try {
                ExpensesApp::Expense badExpense(-100, "Coffee", {ExpensesApp::ExpenseType::Food});
            } catch (const std::invalid_argument& e) {
                EXPECT_STREQ("Expense amount cannot be negative.", e.what());
                throw;
            }
        },
        std::invalid_argument
    );
}
#pragma endregion AMOUNT

#pragma region AMOUNT_STRING
TEST(ExpenseTest, AmountStringFormatting) {
    ExpensesApp::Expense expense(250, "Coffee", {ExpensesApp::ExpenseType::Food});
    EXPECT_EQ(expense.amountStr(), "2.50");
}
#pragma endregion AMOUNT_STRING

#pragma region DESCRIPTION
TEST(ExpenseTest, StoresDescription)
{
    ExpensesApp::Expense expense(25.50, "Groceries", { ExpensesApp::ExpenseType::Food });

    EXPECT_EQ(expense.description(), "Groceries");
}

TEST(ExpenseTest, RejectsEmptyDescription) {
    EXPECT_THROW(
        {
            try {
                ExpensesApp::Expense badExpense(500, "", {ExpensesApp::ExpenseType::Food});
            } catch (const std::invalid_argument& e) {
                EXPECT_STREQ("Expense description cannot be empty.", e.what());
                throw;
            }
        },
        std::invalid_argument
    );
}
#pragma endregion DESCRIPTION

#pragma region DATE + MONTH + YEAR
TEST(ExpenseTest, DatesMonthYearFormatting){
    std::time_t currentTime = std::time(nullptr);
    struct tm datetime = *std::localtime(&currentTime);
    std::stringstream ssMonth;
    ssMonth << std::setw(2) << std::setfill('0') << datetime.tm_mon+1;

    ExpensesApp::Expense expense(25.50, "Groceries", { ExpensesApp::ExpenseType::Food });
    
    //ASSERT_NE(expense.timestamp(), nullptr); // Unlike Expect, if the test is not passed, the test stops and doesnt continue
    //Cannot compare const to nullptr...

    EXPECT_EQ(expense.month(), ssMonth.str());
    EXPECT_EQ(expense.year(), std::to_string(datetime.tm_year+1900));

    char buffer [30];
    std::string wrongFormat = "%d/%m/%Y - %H:%M:%S";
    std::string format = "%d/%m/%Y - %H:%M";
    //strftime(buffer, sizeof(buffer), wrongFormat.c_str(), &datetime);

    //EXPECT_EQ(expense.date(), std::string(buffer));
    strftime(buffer, sizeof(buffer), format.c_str(), &datetime);
    EXPECT_EQ(expense.date(), std::string(buffer));

    //----------------
    std::time_t t = 1710000000;  // fixed timestamp for predictable results
    ExpensesApp::Expense expense2(500, "Lunch", {ExpensesApp::ExpenseType::Food}, t);

    // Depending on local timezone, these may differ.
    // Use localtime and compare to that, or just assert on non-empty output.
    EXPECT_FALSE(expense2.date().empty());
    EXPECT_FALSE(expense2.month().empty());
    EXPECT_FALSE(expense2.year().empty());

}
#pragma endregion DATE + MONTH + YEAR

#pragma region Types
TEST(ExpenseTest, TypeParsingIsCaseInsensitive) {
    EXPECT_EQ(ExpensesApp::Expense::fromString("food"),
              ExpensesApp::ExpenseType::Food);

    EXPECT_EQ(ExpensesApp::Expense::fromString("TRAVEL"),
              ExpensesApp::ExpenseType::Travel);

    EXPECT_THROW(
        ExpensesApp::Expense::fromString("UnknownType"),
        std::invalid_argument
    );
}

TEST(ExpenseTest, TypeParsingListString) {
        std::set<ExpensesApp::ExpenseType> types = {
        ExpensesApp::ExpenseType::Entertainment,
        ExpensesApp::ExpenseType::Food,
        ExpensesApp::ExpenseType::Clothes,
        ExpensesApp::ExpenseType::Gadgets,
        ExpensesApp::ExpenseType::Other,
        ExpensesApp::ExpenseType::Subscription
    };
    std::string typesStr = "Entertainment,Food,Clothes,Gadgets,Other,Subscription";
    EXPECT_EQ(ExpensesApp::Expense::typesFromString(typesStr), types);
}

TEST(ExpenseTest, TypesFromStringParsesAndDeduplicates) {
    auto types = ExpensesApp::Expense::typesFromString("food,travel,FOOD");
    EXPECT_EQ(types.size(), 2u);
    EXPECT_TRUE(types.count(ExpensesApp::ExpenseType::Food));
    EXPECT_TRUE(types.count(ExpensesApp::ExpenseType::Travel));
}
#pragma endregion Types

#pragma region StoringValuesAndTypes
TEST(ExpenseTest, StoresValuesAndTypes) {
    std::set<ExpensesApp::ExpenseType> types = {
        ExpensesApp::ExpenseType::Food,
        ExpensesApp::ExpenseType::Travel
    };

    ExpensesApp::Expense expense(2550, "Groceries", types);

    EXPECT_EQ(expense.amountCents(), 2550);
    EXPECT_EQ(expense.description(), "Groceries");
    EXPECT_TRUE(expense.hasType(ExpensesApp::ExpenseType::Food));
    EXPECT_TRUE(expense.hasType(ExpensesApp::ExpenseType::Travel));
    EXPECT_EQ(expense.types().size(), 2u);
}
#pragma endregion StoringValuesAndTypes