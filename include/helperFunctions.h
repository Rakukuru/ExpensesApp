#pragma once

#include <cctype>    // std::tolower
#include <algorithm>   // std::equal
#include <string> // std::string
#include <ctime> // std::time
#include <vector> // Split return
#include <iomanip> // std::get_time
#include <sstream> // std::istringstream


namespace HelperFunctions{
    // INLINE: the function/variable is stored in memory and evaluated at COMPILE time. Thus might make the app.exe heavier.
    // Basically it copy pastes what's inside the function and replaces the function
    // Good for header only functions, since when calling inline functions during the compilation unit they cannot see the function implementation, only the declaration.
    // STATIC: Only visible during the compilation unit. It creates a copy of this function for everyone who uses it. Thus makes zero sense to use in header functions, instead of inline
    // Only useful for non-class cpp files that might define a function. This functions will be private to them and another cpp file can define the same functionname and not create collision.
    // CONST: Makes the variable unable to be modified
    // USE CONSTEXPR for functions that may be evaluated at compile time. The value of variables in the function must be declared and initialized at compilation time.
    inline bool ichar_equals(char a, char b)
    {
        return std::tolower(static_cast<unsigned char>(a)) ==
            std::tolower(static_cast<unsigned char>(b));
    }

    inline bool CaseInsensitiveEquals(const std::string& a, const std::string& b){
        if (a.size() != b.size()) {
            return false;
        }

        return std::equal(a.begin(), a.end(), b.begin(), b.end(), ichar_equals);
    }

    // Checking if the string contains only digits
    inline bool IsNumeric(const std::string& str) {
        for (char ch : str) {
            if (!isdigit(ch)) {
                return false;
            }
        }
        return true;
    }

    inline std::string HumanReadableTimestamp(const std::time_t& rawtime, std::string format = "%d/%m/%Y - %H:%M"){
        struct tm * dt;
        char buffer [30];
        dt = localtime(&rawtime);
        strftime(buffer, sizeof(buffer), format.c_str(), dt);
        std::string stdBuffer(buffer);
        return stdBuffer;
    }

    inline std::time_t TimestampFromDateTime(const std::string datetime, std::string format = "%d/%m/%Y - %H:%M"){
        std::tm time = {};
        //Must be parsed with the istringstream >> std::get_time. stream is converted into std::tm using format
        std::istringstream stream(datetime);

        stream >> std::get_time(&time, format.c_str());

        if (stream.fail())
        {
            return -1;
        }

        return std::mktime(&time); // convert std::tm to time_t timestamp
    }

    inline std::vector<std::string> Split(std::string s, const std::string& delimiter) {
        std::vector<std::string> tokens;
        size_t pos = 0;
        std::string token;
        while ((pos = s.find(delimiter)) != std::string::npos) {
            token = s.substr(0, pos);
            tokens.push_back(token);
            s.erase(0, pos + delimiter.length());
        }
        tokens.push_back(s);

        return tokens;
    }

}