#include <iostream>
#include <type_traits>
#include <memory>
#include <vector>
#include <string>
#include "type_traits_cpp98.hpp"

// Test types for is_default_constructible
struct HasDefault { HasDefault() {} };
struct NoDefault { NoDefault(int) {} }; // No default constructor
struct ImplicitDefault {}; // Compiler-generated default constructor
struct PrivateDefault { private: PrivateDefault() {} }; // Private default constructor
struct DeletedDefault { DeletedDefault() = delete; }; // Deleted default constructor (C++11)
struct ExplicitDefault { ExplicitDefault() = default; }; // Explicit default constructor (C++11)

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

// Test macro: compares std::is_default_constructible and kim::is_default_constructible
#define TEST_DEFAULT_CONSTRUCTIBLE(From) \
    do { \
        bool std_res = std::is_default_constructible<From>::value; \
        bool kim_res = kim::is_default_constructible<From>::value; \
        std::cout << "[" #From "] " \
                  << "std: " << std::boolalpha << std_res << ", " \
                  << "kim: " << kim_res; \
        if (std_res != kim_res) { \
            std::cerr << " ERROR!" << std::endl; \
            error_num++; \
        } else { \
            std::cout << std::endl; \
        } \
    } while(0)

int main() {
    std::cout << "=== Basic types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int);
    TEST_DEFAULT_CONSTRUCTIBLE(double);
    TEST_DEFAULT_CONSTRUCTIBLE(bool);
    TEST_DEFAULT_CONSTRUCTIBLE(char);
    TEST_DEFAULT_CONSTRUCTIBLE(void); // void cannot be constructed

    std::cout << "\n=== Custom classes ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(HasDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(NoDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(ImplicitDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(PrivateDefault); // Private ctor is not accessible
    TEST_DEFAULT_CONSTRUCTIBLE(DeletedDefault); // Deleted ctor (C++11)
    TEST_DEFAULT_CONSTRUCTIBLE(ExplicitDefault); // Explicit default ctor (C++11)
    TEST_DEFAULT_CONSTRUCTIBLE(DerivedFromHasDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(DerivedFromNoDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(HasNoDefaultMember);
    TEST_DEFAULT_CONSTRUCTIBLE(ConstMember);
    TEST_DEFAULT_CONSTRUCTIBLE(ConstMemberNoInit);
    TEST_DEFAULT_CONSTRUCTIBLE(VolatileMember);
    TEST_DEFAULT_CONSTRUCTIBLE(Abstract); // Abstract class cannot be instantiated

    std::cout << "\n=== Arrays ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int[5]); // Elements are default-constructible
    TEST_DEFAULT_CONSTRUCTIBLE(ImplicitDefault[3]);
    TEST_DEFAULT_CONSTRUCTIBLE(NoDefault[2]); // Elements are not default-constructible
    TEST_DEFAULT_CONSTRUCTIBLE(int[]); // Unknown bound array

    std::cout << "\n=== Pointers and references ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(int*);
    TEST_DEFAULT_CONSTRUCTIBLE(void*);
    TEST_DEFAULT_CONSTRUCTIBLE(const int*);
    TEST_DEFAULT_CONSTRUCTIBLE(int&); // References cannot be default-constructed
    TEST_DEFAULT_CONSTRUCTIBLE(const int&);
    TEST_DEFAULT_CONSTRUCTIBLE(int&&); // Rvalue references (C++11)

    std::cout << "\n=== CV-qualified types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(const int); // const fundamental type (no default ctor)
    TEST_DEFAULT_CONSTRUCTIBLE(const ImplicitDefault); // const class with default ctor
    TEST_DEFAULT_CONSTRUCTIBLE(volatile int); // volatile fundamental type
    TEST_DEFAULT_CONSTRUCTIBLE(volatile ImplicitDefault);
    TEST_DEFAULT_CONSTRUCTIBLE(const volatile int);
    TEST_DEFAULT_CONSTRUCTIBLE(const volatile ImplicitDefault);

    std::cout << "\n=== Functions and function pointers ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(void()); // Function type
    TEST_DEFAULT_CONSTRUCTIBLE(void(*)()); // Function pointer

    std::cout << "\n=== Standard library types ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(std::string);
    TEST_DEFAULT_CONSTRUCTIBLE(std::vector<int>);
    TEST_DEFAULT_CONSTRUCTIBLE(std::unique_ptr<int>); // C++11
    TEST_DEFAULT_CONSTRUCTIBLE(std::nullptr_t); // C++11

    std::cout << "\n=== Enums ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(MyEnum);

    std::cout << "\n=== Template classes ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(TemplateWithDefault<int>);
    TEST_DEFAULT_CONSTRUCTIBLE(TemplateWithDefault<NoDefault>); // Template with non-default member

    std::cout << "\n=== Unions ===" << std::endl;
    TEST_DEFAULT_CONSTRUCTIBLE(MyUnion);
    TEST_DEFAULT_CONSTRUCTIBLE(UnionWithCtor);

    std::cout << "\n*********************************************************" << std::endl;
    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " errors" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " errors" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp11_error_number: " << error_num << std::endl;


    fflush(stdout);
    return 0;
}
