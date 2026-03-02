// Joshua Udrea
// CS405 Exceptions Prof Demory
// Exceptions.cpp
// Demonstrates proper exception handling, custom exceptions,
// and best practices for robust C++ error management.

#include <iostream>
#include <stdexcept>
#include <exception>
#include <string>

///////////////////////////////////////////////////////////////
// Custom Exception Class
///////////////////////////////////////////////////////////////
class CustomApplicationException : public std::exception {
private:
    std::string message;

public:
    explicit CustomApplicationException(const std::string& msg)
        : message(msg) {
    }

    // Override what() to return custom message
    const char* what() const noexcept override {
        return message.c_str();
    }
};

///////////////////////////////////////////////////////////////
// Function that throws a STANDARD exception
///////////////////////////////////////////////////////////////
bool do_even_more_custom_application_logic()
{
    std::cout << "Running Even More Custom Application Logic." << std::endl;

    // Throwing a standard exception
    throw std::runtime_error("Standard exception occurred in even more custom logic.");

    return true;
}

///////////////////////////////////////////////////////////////
// Function that catches std::exception and throws CUSTOM one
///////////////////////////////////////////////////////////////
void do_custom_application_logic()
{
    std::cout << "Running Custom Application Logic." << std::endl;

    try {
        // Wrapped call as required
        if (do_even_more_custom_application_logic()) {
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& ex) {
        // Catch standard exception and continue
        std::cout << "[Handled std::exception] " << ex.what() << std::endl;
    }

    // Throwing custom exception to be caught in main
    throw CustomApplicationException("Custom application failure after logic stage.");

    std::cout << "Leaving Custom Application Logic." << std::endl;
}

///////////////////////////////////////////////////////////////
// Division function with standard exception
///////////////////////////////////////////////////////////////
float divide(float num, float den)
{
    if (den == 0.0f) {
        // Standard C++ exception for invalid math operation
        throw std::overflow_error("Divide by zero error.");
    }

    return (num / den);
}

///////////////////////////////////////////////////////////////
// Function that ONLY catches divide() exception
///////////////////////////////////////////////////////////////
void do_division() noexcept
{
    float numerator = 10.0f;
    float denominator = 0;

    try {
        auto result = divide(numerator, denominator);
        std::cout << "divide(" << numerator << ", " << denominator << ") = " << result << std::endl;
    }
    catch (const std::overflow_error& ex) {
        // Specifically catching divide error
        std::cout << "[Division Error] " << ex.what() << std::endl;
    }
}

///////////////////////////////////////////////////////////////
// MAIN — catches custom, standard, and catch-all
///////////////////////////////////////////////////////////////
int main()
{
    std::cout << "Exceptions Tests!" << std::endl;

    try {
        do_division();
        do_custom_application_logic();
    }
    catch (const CustomApplicationException& ex) {
        std::cout << "[Custom Exception Caught in main] " << ex.what() << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << "[Standard Exception Caught in main] " << ex.what() << std::endl;
    }
    catch (...) {
        std::cout << "[Unknown Exception] An unexpected error occurred." << std::endl;
    }

    std::cout << "Program continues safely after exception handling." << std::endl;
}