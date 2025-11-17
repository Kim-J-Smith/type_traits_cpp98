#include <iostream>
#include <type_traits>
#include <memory>
#include <vector>
#include "type_traits_cpp98.hpp"

// Helper classes for testing
struct Base {};
struct Derived : Base {}; // Inheritance relationship (Derived inherits from Base)
struct ConvertibleToInt { operator int() const { return 0; } }; // Conversion operator (converts to int)
struct ConvertibleToBase { operator Base() const { return Base{}; } }; // Conversion operator (converts to Base)
struct ExplicitCtor { explicit ExplicitCtor(int) {} }; // Explicit constructor (implicit conversion not allowed)

int error_num = 0;

// Test macro: simplifies repeated test code
// Checks if type From is convertible to type To, compares results between standard library (std) and custom implementation (kim)
#define TEST_CONVERT(From, To) \
    do { \
        bool std_res = std::is_convertible<From, To>::value; \
        bool kim_res = kim::is_convertible<From, To>::value; \
        std::cout << "[" << #From " -> " #To "] " \
                  << "std: " << std::boolalpha << std_res << ", " \
                  << "kim: " << kim_res; \
        if (std_res != kim_res) {std::cerr << " ERROR!" << std::endl; error_num++; } \
        else {std::cout << std::endl;} \
    } while(0)

int main() {
    std::cout << "=== basic ===" << "\n";
    TEST_CONVERT(int, int);               // Same type conversion (allowed)
    TEST_CONVERT(int, long);              // Widening conversion (int to long, allowed)
    TEST_CONVERT(long, int);              // Narrowing conversion (allowed for implicit conversion)
    TEST_CONVERT(int, float);             // Integer to floating-point conversion
    TEST_CONVERT(float, int);             // Floating-point to integer conversion
    TEST_CONVERT(int, bool);              // Integer to bool conversion
    TEST_CONVERT(bool, int);              // bool to integer conversion
    TEST_CONVERT(void*, int*);            // void* to other pointers (not allowed)
    TEST_CONVERT(int*, void*);            // Other pointers to void* (allowed)

    std::cout << "\n=== ref ===" << "\n";
    TEST_CONVERT(int, int&);              // Rvalue to non-const lvalue reference (not allowed)
    TEST_CONVERT(int, const int&);        // Rvalue to const lvalue reference (allowed)
    TEST_CONVERT(Derived&, Base&);        // Derived class lvalue reference to base class (allowed)
    TEST_CONVERT(const int, int&);        // const object to non-const reference (not allowed)
    TEST_CONVERT(int, int&&);             // Rvalue to rvalue reference (allowed, C++11 rvalue reference feature)
    TEST_CONVERT(int&, int&&);            // Lvalue reference to rvalue reference (not allowed)
    TEST_CONVERT(Derived&&, Base&&);      // Derived class rvalue reference to base class rvalue reference (allowed)

    std::cout << "\n=== array and func ===" << "\n";
    TEST_CONVERT(int[5], int*);           // Array to pointer decay (allowed)
    TEST_CONVERT(int[], int*);            // Unknown-size array to pointer (allowed)
    TEST_CONVERT(int*, int[5]);           // Pointer to array (not allowed)
    TEST_CONVERT(void(), void(*)());      // Function to function pointer (allowed)
    TEST_CONVERT(void(*)(int), void(int));// Function pointer to function type (not allowed)
    TEST_CONVERT(int(int, int), int(*)(int, int)); // Function to function pointer (allowed)

    std::cout << "\n=== class ===" << "\n";
    TEST_CONVERT(Derived, Base);          // Derived class to base class (allowed, upcasting)
    TEST_CONVERT(Base, Derived);          // Base class to derived class (not allowed, downcasting without explicit conversion)
    TEST_CONVERT(ConvertibleToInt, int);  // Class with conversion operator to int (allowed)
    TEST_CONVERT(ConvertibleToBase, Base);// Class with conversion operator to Base (allowed)
    TEST_CONVERT(int, ExplicitCtor);      // Conversion to class with explicit constructor (not allowed)
    TEST_CONVERT(std::string, const char*); // std::string to const char* (allowed via c_str() in C++11)

    std::cout << "\n=== void ===" << "\n";
    TEST_CONVERT(void, void);             // void to void (allowed)
    TEST_CONVERT(int, void);              // Other types to void (not allowed)
    TEST_CONVERT(void, int);              // void to other types (not allowed)
    TEST_CONVERT(void*, void);            // Pointer to void (not allowed)

    std::cout << "\n=== cv ===" << "\n";
    TEST_CONVERT(int, const int);         // Non-const to const (allowed)
    TEST_CONVERT(const int, int);         // const to non-const (allowed during object copy)
    TEST_CONVERT(volatile int, int);      // volatile to non-volatile (allowed during object copy)
    TEST_CONVERT(int*, const int*);       // Pointer to const pointer (allowed)
    TEST_CONVERT(const int*, int*);       // const pointer to non-const pointer (not allowed)

    std::cout << "\n=== special ===" << "\n";
    TEST_CONVERT(std::nullptr_t, void*);  // nullptr_t to void* (allowed, C++11 nullptr feature)
    TEST_CONVERT(std::nullptr_t, int*);   // nullptr_t to int* (allowed, C++11 nullptr feature)
    TEST_CONVERT(int, std::nullptr_t);    // int to nullptr_t (not allowed)
    TEST_CONVERT(std::vector<int>, std::vector<long>); // Cross-type container conversion (not allowed)

    TEST_CONVERT(int[5], const int*);     // Array to const pointer (allowed)
    TEST_CONVERT(int[], const int*);      // Unknown-size array to const pointer (allowed)
    TEST_CONVERT(int[5], void*);          // Array to void* (allowed)
    TEST_CONVERT(int[], void*);           // Unknown-size array to void* (allowed)

    TEST_CONVERT(void (), void (*const) ()); // Function to const function pointer (allowed)
    TEST_CONVERT(void (), void (*volatile) ()); // Function to volatile function pointer (allowed)
    TEST_CONVERT(void (), void*);         // Function to void* (not allowed)
    TEST_CONVERT(void (), void* const);   // Function to const void* (not allowed)
    TEST_CONVERT(void (), const void*);   // Function to const void* (not allowed)
    TEST_CONVERT(int[], void* const);     // Unknown-size array to const void* (allowed)
    TEST_CONVERT(int[], const void*);     // Unknown-size array to const void* (allowed)
    TEST_CONVERT(int[], int);             // Array to integer (not allowed)

    std::cout << "\nSpecial Case" << std::endl;
    TEST_CONVERT(int(*)[], int(**)[]);    // Pointer to array of int to pointer to pointer to array of int (not allowed)

    std::cout << "*********************************************************" << std::endl;

    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " error" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " error" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp11_error_number: " << error_num << std::endl;

    fflush(stdout);

    return 0;
}
