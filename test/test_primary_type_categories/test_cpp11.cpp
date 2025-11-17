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
    std::cout << "=== is_void ===" << std::endl;
    TEST_TRAIT(is_void, void);
    TEST_TRAIT(is_void, int);
    TEST_TRAIT(is_void, const void);
    TEST_TRAIT(is_void, volatile void);
    TEST_TRAIT(is_void, void*);

    std::cout << "\n=== is_integral ===" << std::endl;
    TEST_TRAIT(is_integral, bool);
    TEST_TRAIT(is_integral, char);
    TEST_TRAIT(is_integral, signed char);
    TEST_TRAIT(is_integral, unsigned char);
    TEST_TRAIT(is_integral, short);
    TEST_TRAIT(is_integral, unsigned short);
    TEST_TRAIT(is_integral, int);
    TEST_TRAIT(is_integral, unsigned int);
    TEST_TRAIT(is_integral, long);
    TEST_TRAIT(is_integral, unsigned long);
    TEST_TRAIT(is_integral, long long);
    TEST_TRAIT(is_integral, unsigned long long);
    TEST_TRAIT(is_integral, char16_t);
    TEST_TRAIT(is_integral, char32_t);
    TEST_TRAIT(is_integral, float);
    TEST_TRAIT(is_integral, double);
    TEST_TRAIT(is_integral, TestClass);

    std::cout << "\n=== is_floating_point ===" << std::endl;
    TEST_TRAIT(is_floating_point, float);
    TEST_TRAIT(is_floating_point, double);
    TEST_TRAIT(is_floating_point, long double);
    TEST_TRAIT(is_floating_point, int);
    TEST_TRAIT(is_floating_point, bool);
    TEST_TRAIT(is_floating_point, TestClass);
    TEST_TRAIT(is_floating_point, const float);
    TEST_TRAIT(is_floating_point, volatile double);

    std::cout << "\n=== is_array ===" << std::endl;
    TEST_TRAIT(is_array, int[]);
    TEST_TRAIT(is_array, int[5]);
    TEST_TRAIT(is_array, char[]);
    TEST_TRAIT(is_array, TestClass[10]);
    TEST_TRAIT(is_array, int*);
    TEST_TRAIT(is_array, int);
    TEST_TRAIT(is_array, TestClass);

    std::cout << "\n=== is_pointer ===" << std::endl;
    TEST_TRAIT(is_pointer, int*);
    TEST_TRAIT(is_pointer, const int*);
    TEST_TRAIT(is_pointer, volatile int*);
    TEST_TRAIT(is_pointer, TestClass*);
    TEST_TRAIT(is_pointer, void*);
    TEST_TRAIT(is_pointer, std::nullptr_t);
    TEST_TRAIT(is_pointer, int);
    TEST_TRAIT(is_pointer, int&);
    TEST_TRAIT(is_pointer, int[5]);
    TEST_TRAIT(is_pointer, void (*)());

    std::cout << "\n=== is_lvalue_reference ===" << std::endl;
    TEST_TRAIT(is_lvalue_reference, int&);
    TEST_TRAIT(is_lvalue_reference, const int&);
    TEST_TRAIT(is_lvalue_reference, TestClass&);
    TEST_TRAIT(is_lvalue_reference, int&&);
    TEST_TRAIT(is_lvalue_reference, int);
    TEST_TRAIT(is_lvalue_reference, int*);

    std::cout << "\n=== is_rvalue_reference ===" << std::endl;
    TEST_TRAIT(is_rvalue_reference, int&&);
    TEST_TRAIT(is_rvalue_reference, const int&&);
    TEST_TRAIT(is_rvalue_reference, TestClass&&);
    TEST_TRAIT(is_rvalue_reference, int&);
    TEST_TRAIT(is_rvalue_reference, int);
    TEST_TRAIT(is_rvalue_reference, int*);

    std::cout << "\n=== is_member_object_pointer ===" << std::endl;
    TEST_TRAIT(is_member_object_pointer, int TestClass::*);
    TEST_TRAIT(is_member_object_pointer, float TestClass::*);
    TEST_TRAIT(is_member_object_pointer, TestClass TestClass::*);
    TEST_TRAIT(is_member_object_pointer, void (TestClass::*)());
    TEST_TRAIT(is_member_object_pointer, int*);
    TEST_TRAIT(is_member_object_pointer, int);

    std::cout << "\n=== is_member_function_pointer ===" << std::endl;
    TEST_TRAIT(is_member_function_pointer, void (TestClass::*)());
    TEST_TRAIT(is_member_function_pointer, int (TestClass::*)(int));
    TEST_TRAIT(is_member_function_pointer, int TestClass::*);
    TEST_TRAIT(is_member_function_pointer, void (*)());
    TEST_TRAIT(is_member_function_pointer, int);

    std::cout << "\n=== is_enum ===" << std::endl;
    TEST_TRAIT(is_enum, TestEnum);
    TEST_TRAIT(is_enum, int);
    TEST_TRAIT(is_enum, TestClass);
    TEST_TRAIT(is_enum, TestUnion);

    std::cout << "\n=== is_union ===" << std::endl;
    TEST_TRAIT(is_union, TestUnion);
    TEST_TRAIT(is_union, TestClass);
    TEST_TRAIT(is_union, TestEnum);
    TEST_TRAIT(is_union, int);

    std::cout << "\n=== is_class ===" << std::endl;
    TEST_TRAIT(is_class, TestClass);
    TEST_TRAIT(is_class, int);
    TEST_TRAIT(is_class, TestEnum);
    TEST_TRAIT(is_class, TestUnion);
    TEST_TRAIT(is_class, char*);

    std::cout << "\n=== is_function ===" << std::endl;
    TEST_TRAIT(is_function, void());
    TEST_TRAIT(is_function, int(int));
    TEST_TRAIT(is_function, void(*)(int));
    TEST_TRAIT(is_function, int);
    TEST_TRAIT(is_function, TestClass);
    TEST_TRAIT(is_function, int*);
    TEST_TRAIT(is_function, decltype(test_func));
    TEST_TRAIT(is_function, decltype(test_func_int));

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
