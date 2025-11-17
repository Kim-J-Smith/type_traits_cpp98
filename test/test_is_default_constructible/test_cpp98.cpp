#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include "type_traits_cpp98.hpp"

// Test types for is_default_constructible (C++98 compatible)
struct HasDefault { HasDefault() {} };
struct NoDefault { NoDefault(int) {} }; // No default constructor
struct ImplicitDefault {}; // Compiler-generated default constructor
struct PrivateDefault { private: PrivateDefault() {} }; // Private default constructor

// Inheritance cases
struct DerivedFromHasDefault : HasDefault {}; // Inherits default constructor
struct DerivedFromNoDefault : NoDefault {}; // No default constructor (base has no default)

// Classes with members
struct HasNoDefaultMember { NoDefault m; }; // Member has no default constructor
struct ConstMember { const int x; ConstMember() : x(0) {} }; // Const member with init
struct ConstMemberNoInit { const int x; }; // Const member without init (no default ctor)
struct VolatileMember { volatile int x; }; // Volatile member (has default ctor)

// Abstract class (pure virtual function)
struct Abstract { virtual void f() = 0; };

// Enum
enum MyEnum { A, B };

// Template class
template <typename T> struct TemplateWithDefault { TemplateWithDefault() {} };

// Union
union MyUnion { int i; double d; }; // Has default constructor
union UnionWithCtor { int i; UnionWithCtor(int x) : i(x) {} }; // No default constructor

int error_num = 0;

// Test macro: compares kim::is_default_constructible with expected result
#define TEST_DEFAULT_CONSTRUCTIBLE(From, expected) \
    do { \
        bool kim_res = kim::is_default_constructible<From>::value; \
        std::cout << "[" #From "] " \
                  << "expected: " << std::boolalpha << expected << ", " \
                  << "kim: " << kim_res; \
        if (expected != kim_res) { \
            std::cerr << " ERROR!" << std::endl; \
            error_num++; \
        } else { \
            std::cout << std::endl; \
        } \
    } while(0)

int main() {
    std::cout << "=== Basic types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int, true);
    TEST_DEFAULT_CONSTRUCTIBLE(double, true);
    TEST_DEFAULT_CONSTRUCTIBLE(bool, true);
    TEST_DEFAULT_CONSTRUCTIBLE(char, true);
    TEST_DEFAULT_CONSTRUCTIBLE(void, false); // void cannot be constructed

    std::cout << "\n=== Custom classes ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(HasDefault, true);
    TEST_DEFAULT_CONSTRUCTIBLE(NoDefault, false);
    TEST_DEFAULT_CONSTRUCTIBLE(ImplicitDefault, true);
    TEST_DEFAULT_CONSTRUCTIBLE(PrivateDefault, false); // Private ctor is not accessible
    TEST_DEFAULT_CONSTRUCTIBLE(DerivedFromHasDefault, true);
    TEST_DEFAULT_CONSTRUCTIBLE(DerivedFromNoDefault, false);
    TEST_DEFAULT_CONSTRUCTIBLE(HasNoDefaultMember, false);
    TEST_DEFAULT_CONSTRUCTIBLE(ConstMember, true);
    TEST_DEFAULT_CONSTRUCTIBLE(ConstMemberNoInit, false);
    TEST_DEFAULT_CONSTRUCTIBLE(VolatileMember, true);
    TEST_DEFAULT_CONSTRUCTIBLE(Abstract, false); // Abstract class cannot be instantiated

    std::cout << "\n=== Arrays ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int[5], true); // Elements are default-constructible
    TEST_DEFAULT_CONSTRUCTIBLE(ImplicitDefault[3], true);
    TEST_DEFAULT_CONSTRUCTIBLE(NoDefault[2], false); // Elements are not default-constructible
    TEST_DEFAULT_CONSTRUCTIBLE(int[], false); // Unknown bound array

    std::cout << "\n=== Pointers and references ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int*, true);
    TEST_DEFAULT_CONSTRUCTIBLE(void*, true);
    TEST_DEFAULT_CONSTRUCTIBLE(const int*, true);
    TEST_DEFAULT_CONSTRUCTIBLE(int&, false); // References cannot be default-constructed
    TEST_DEFAULT_CONSTRUCTIBLE(const int&, false);

    std::cout << "\n=== CV-qualified types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(const int, true); // const fundamental type (no default ctor)
    TEST_DEFAULT_CONSTRUCTIBLE(const ImplicitDefault, true); // const class with default ctor
    TEST_DEFAULT_CONSTRUCTIBLE(volatile int, true); // volatile fundamental type
    TEST_DEFAULT_CONSTRUCTIBLE(volatile ImplicitDefault, true);
    TEST_DEFAULT_CONSTRUCTIBLE(const volatile int, true);
    TEST_DEFAULT_CONSTRUCTIBLE(const volatile ImplicitDefault, true);

    std::cout << "\n=== Functions and function pointers ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(void(), false); // Function type
    TEST_DEFAULT_CONSTRUCTIBLE(void(*)(), true); // Function pointer

    std::cout << "\n=== Standard library types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(std::string, true);
    TEST_DEFAULT_CONSTRUCTIBLE(std::vector<int>, true);
    TEST_DEFAULT_CONSTRUCTIBLE(std::auto_ptr<int>, true); // C++98

    std::cout << "\n=== Enums ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(MyEnum, true);

    std::cout << "\n=== Template classes ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(TemplateWithDefault<int>, true);
    TEST_DEFAULT_CONSTRUCTIBLE(TemplateWithDefault<NoDefault>, true); // Template with non-default member

    std::cout << "\n=== Unions ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(MyUnion, true);
    TEST_DEFAULT_CONSTRUCTIBLE(UnionWithCtor, false);

    std::cout << "\n*********************************************************" << std::endl;
    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " errors" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " errors" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp98_error_number: " << error_num << std::endl;

    fflush(stdout);
    return 0;
}
