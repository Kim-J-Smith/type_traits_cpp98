#include <iostream>
#include <type_traits>
#include "type_traits_cpp98.hpp"

int error_num = 0;

// 测试宏：比较自定义实现与标准库实现
#define TEST_TRAIT(Trait, Type) \
    do { \
        bool std_res = std::Trait<Type>::value; \
        bool kim_res = kim::Trait<Type>::value; \
        std::cout << "[" #Trait "<" #Type ">] " \
                  << "std: " << std::boolalpha << std_res << ", " \
                  << "kim: " << kim_res; \
        if (std_res != kim_res) { \
            std::cerr << " ERROR!" << std::endl; \
            error_num++; \
        } else { \
            std::cout << std::endl; \
        } \
    } while(0)

// 辅助测试类型
struct TestClass {};
union TestUnion { int x; float y; };
enum TestEnum { A, B, C };
void test_func() {}
int test_func_int(int) { return 0; }

int main() {
    std::cout << "=== is_reference ===" << std::endl;
    TEST_TRAIT(is_reference, int&);
    TEST_TRAIT(is_reference, const int&);
    TEST_TRAIT(is_reference, TestClass&);
    TEST_TRAIT(is_reference, int&&);
    TEST_TRAIT(is_reference, const int&&);
    TEST_TRAIT(is_reference, int);
    TEST_TRAIT(is_reference, int*);
    TEST_TRAIT(is_reference, void());

    std::cout << "\n=== is_arithmetic ===" << std::endl;
    TEST_TRAIT(is_arithmetic, int);
    TEST_TRAIT(is_arithmetic, long long);
    TEST_TRAIT(is_arithmetic, float);
    TEST_TRAIT(is_arithmetic, double);
    TEST_TRAIT(is_arithmetic, long double);
    TEST_TRAIT(is_arithmetic, bool);
    TEST_TRAIT(is_arithmetic, char);
    TEST_TRAIT(is_arithmetic, char16_t);
    TEST_TRAIT(is_arithmetic, char32_t);
    TEST_TRAIT(is_arithmetic, TestClass);
    TEST_TRAIT(is_arithmetic, int*);
    TEST_TRAIT(is_arithmetic, void);
    TEST_TRAIT(is_arithmetic, int&);

    std::cout << "\n=== is_fundamental ===" << std::endl;
    TEST_TRAIT(is_fundamental, int);
    TEST_TRAIT(is_fundamental, float);
    TEST_TRAIT(is_fundamental, void);
    TEST_TRAIT(is_fundamental, bool);
    TEST_TRAIT(is_fundamental, char);
    TEST_TRAIT(is_fundamental, std::nullptr_t);
    TEST_TRAIT(is_fundamental, long double);
    TEST_TRAIT(is_fundamental, char16_t);
    TEST_TRAIT(is_fundamental, TestClass);
    TEST_TRAIT(is_fundamental, int*);
    TEST_TRAIT(is_fundamental, int&);
    TEST_TRAIT(is_fundamental, void*);

    std::cout << "\n=== is_member_pointer ===" << std::endl;
    TEST_TRAIT(is_member_pointer, int TestClass::*);
    TEST_TRAIT(is_member_pointer, void (TestClass::*)());
    TEST_TRAIT(is_member_pointer, int (TestClass::*)(int, float));
    TEST_TRAIT(is_member_pointer, int*);
    TEST_TRAIT(is_member_pointer, void (*)());
    TEST_TRAIT(is_member_pointer, int);
    TEST_TRAIT(is_member_pointer, TestClass);
    TEST_TRAIT(is_member_pointer, std::nullptr_t);

    std::cout << "\n=== is_scalar ===" << std::endl;
    TEST_TRAIT(is_scalar, int);
    TEST_TRAIT(is_scalar, float);
    TEST_TRAIT(is_scalar, TestEnum);
    TEST_TRAIT(is_scalar, int*);
    TEST_TRAIT(is_scalar, void*);
    TEST_TRAIT(is_scalar, int TestClass::*);
    TEST_TRAIT(is_scalar, std::nullptr_t);
    TEST_TRAIT(is_scalar, const double);
    TEST_TRAIT(is_scalar, int&);
    TEST_TRAIT(is_scalar, int[]);
    TEST_TRAIT(is_scalar, TestClass);
    TEST_TRAIT(is_scalar, void());

    std::cout << "\n=== is_object ===" << std::endl;
    TEST_TRAIT(is_object, int);
    TEST_TRAIT(is_object, TestClass);
    TEST_TRAIT(is_object, TestUnion);
    TEST_TRAIT(is_object, TestEnum);
    TEST_TRAIT(is_object, int*);
    TEST_TRAIT(is_object, int[]);
    TEST_TRAIT(is_object, const float);
    TEST_TRAIT(is_object, void);
    TEST_TRAIT(is_object, int&);
    TEST_TRAIT(is_object, int&&);
    TEST_TRAIT(is_object, void());

    std::cout << "\n=== is_compound ===" << std::endl;
    TEST_TRAIT(is_compound, int*);
    TEST_TRAIT(is_compound, int&);
    TEST_TRAIT(is_compound, int&&);
    TEST_TRAIT(is_compound, TestClass);
    TEST_TRAIT(is_compound, int[]);
    TEST_TRAIT(is_compound, int TestClass::*);
    TEST_TRAIT(is_compound, void());
    TEST_TRAIT(is_compound, const int);
    TEST_TRAIT(is_compound, int);
    TEST_TRAIT(is_compound, float);
    TEST_TRAIT(is_compound, void);
    TEST_TRAIT(is_compound, bool);
    TEST_TRAIT(is_compound, std::nullptr_t);

    std::cout << "\n*********************************************************" << std::endl;
    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " error" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " errors" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp11_error_number: " << error_num << std::endl;

    return 0;
}
