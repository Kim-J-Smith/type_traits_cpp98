#include <iostream>
#include <memory>
#include <vector>
#include "type_traits_cpp98.hpp"

// Helper classes for testing
struct Base {};
struct Derived : Base {}; // Inheritance relationship (Derived inherits from Base)
struct ConvertibleToInt { operator int() const { return 0; } }; // Conversion operator (converts to int)
struct ConvertibleToBase { operator Base() const { return Base(); } }; // Conversion operator (converts to Base)
struct ExplicitCtor { explicit ExplicitCtor(int) {} }; // Explicit constructor (implicit conversion not allowed)
struct NoDefault { NoDefault(int) {} operator int() const { return 0; } };
struct PrivConstruct { private: PrivConstruct() {} public: operator int() const { return 0; } };
struct VirtualStruct { virtual void do_something() {} };

int error_num = 0;

// Test macro: simplifies repeated test code
// Checks if type From is convertible to type To, compares the result of custom implementation (kim) with the expected value
#define TEST_CONVERT(From, To, right_answer) \
    do { \
        bool kim_res = kim::is_convertible<From, To>::value; \
        std::cout << "[" << #From " -> " #To "] " \
                  << "std: " << std::boolalpha << right_answer << ", " \
                  << "kim: " << kim_res; \
        if (right_answer != kim_res) {std::cerr << " ERROR!" << std::endl; error_num++;} \
        else {std::cout << std::endl;} \
    } while(0)

int main() {
    std::cout << "=== basic ===" << "\n";
    TEST_CONVERT(int, int, true);                // Same type conversion (allowed)
    TEST_CONVERT(int, long, true);               // Widening conversion (int to long, allowed)
    TEST_CONVERT(long, int, true);               // Narrowing conversion (allowed for implicit conversion)
    TEST_CONVERT(int, float, true);              // Integer to floating-point conversion
    TEST_CONVERT(float, int, true);              // Floating-point to integer conversion
    TEST_CONVERT(int, bool, true);               // Integer to bool conversion
    TEST_CONVERT(bool, int, true);               // bool to integer conversion
    TEST_CONVERT(void*, int*, false);            // void* to other pointers (not allowed)
    TEST_CONVERT(int*, void*, true);             // Other pointers to void* (allowed)

    std::cout << "\n=== ref ===" << "\n";
    TEST_CONVERT(int, int&, false);              // Rvalue to non-const lvalue reference (not allowed)
    TEST_CONVERT(int, const int&, true);         // Rvalue to const lvalue reference (allowed)
    TEST_CONVERT(Derived&, Base&, true);         // Derived class lvalue reference to base class (allowed)
    TEST_CONVERT(const int, int&, false);        // const object to non-const reference (not allowed)

    std::cout << "\n=== array and func ===" << "\n";
    TEST_CONVERT(int[5], int*, true);            // Array to pointer decay (allowed)
    TEST_CONVERT(int[], int*, true);             // Unknown-size array to pointer (allowed)
    TEST_CONVERT(int*, int[5], false);           // Pointer to array (not allowed)
    TEST_CONVERT(void(), void(*)(), true);       // Function to function pointer (allowed)
    TEST_CONVERT(void(*)(int), void(int), false);// Function pointer to function type (not allowed)
    TEST_CONVERT(int(int, int), int(*)(int, int), true); // Function to function pointer (allowed)

    std::cout << "\n=== class ===" << "\n";
    TEST_CONVERT(Derived, Base, true);           // Derived class to base class (allowed, upcasting)
    TEST_CONVERT(Base, Derived, false);          // Base class to derived class (not allowed, downcasting without explicit conversion)
    TEST_CONVERT(ConvertibleToInt, int, true);   // Class with conversion operator to int (allowed)
    TEST_CONVERT(ConvertibleToBase, Base, true); // Class with conversion operator to Base (allowed)
    TEST_CONVERT(int, ExplicitCtor, false);      // Conversion to class with explicit constructor (not allowed)
    TEST_CONVERT(std::string, const char*, false);// std::string to const char* (no implicit conversion in C++98)

    std::cout << "\n=== void ===" << "\n";
    TEST_CONVERT(void, void, true);              // void to void (allowed)
    TEST_CONVERT(int, void, false);              // Other types to void (not allowed)
    TEST_CONVERT(void, int, false);              // void to other types (not allowed)
    TEST_CONVERT(void*, void, false);            // Pointer to void (not allowed)

    std::cout << "\n=== cv ===" << "\n";
    TEST_CONVERT(int, const int, true);          // Non-const to const (allowed)
    TEST_CONVERT(const int, int, true);          // const to non-const (allowed during object copy)
    TEST_CONVERT(volatile int, int, true);       // volatile to non-volatile (allowed during object copy)
    TEST_CONVERT(int*, const int*, true);        // Pointer to const pointer (allowed)
    TEST_CONVERT(const int*, int*, false);       // const pointer to non-const pointer (not allowed)

    std::cout << "\n=== special ===" << "\n";
    TEST_CONVERT(std::vector<int>, std::vector<long>, false); // Cross-type container conversion (not allowed)
    TEST_CONVERT(int[5], const int*, true);      // Array to const pointer (allowed)
    TEST_CONVERT(int[], const int*, true);       // Unknown-size array to const pointer (allowed)
    TEST_CONVERT(int[5], void*, true);           // Array to void* (allowed)
    TEST_CONVERT(int[], void*, true);            // Unknown-size array to void* (allowed)
    TEST_CONVERT(void(), void (*const)(), true); // Function to const function pointer (allowed)
    TEST_CONVERT(void(), void (*volatile)(), true); // Function to volatile function pointer (allowed)
    TEST_CONVERT(void(), void*, false);          // Function to void* (not allowed)
    TEST_CONVERT(void(), void* const, false);    // Function to const void* (not allowed)
    TEST_CONVERT(void(), const void*, false);    // Function to const void* (not allowed)
    TEST_CONVERT(int[], void* const, true);      // Unknown-size array to const void* (allowed)
    TEST_CONVERT(int[], const void*, true);      // Unknown-size array to const void* (allowed)
    TEST_CONVERT(int[], int, false);             // Array to integer (not allowed)

    std::cout << "\nSpecial Case" << std::endl;
    TEST_CONVERT(int(*)[], int(**)[], false);    // Pointer to array of int to pointer to pointer to array of int (not allowed)
    TEST_CONVERT(NoDefault, int, true);         // check NoDefault
    TEST_CONVERT(PrivConstruct, int, true);
    TEST_CONVERT(VirtualStruct, int, false);

    std::cout << "\n\n" << std::endl;

    std::cout << "*********************************************************" << std::endl;

    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " error" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " error" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp98_error_number: " << error_num << std::endl;

    fflush(stdout);

    return 0;
}
