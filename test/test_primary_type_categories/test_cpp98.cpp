#include <iostream>
#include "type_traits_cpp98.hpp"

int error_num = 0;

// 测试宏：比较自定义实现与预期结果
#define TEST_TRAIT(Trait, Type, Expected) \
    do { \
        bool kim_res = kim::Trait<Type>::value; \
        std::cout << "kim::" #Trait "<" #Type ">: " << std::boolalpha << kim_res \
                  << " (expected: " << Expected << ")"; \
        if (kim_res != Expected) { \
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
    TEST_TRAIT(is_void, void, true);
    TEST_TRAIT(is_void, int, false);
    TEST_TRAIT(is_void, const void, true);
    TEST_TRAIT(is_void, volatile void, true);
    TEST_TRAIT(is_void, void*, false);

    std::cout << "\n=== is_integral ===" << std::endl;
    TEST_TRAIT(is_integral, bool, true);
    TEST_TRAIT(is_integral, char, true);
    TEST_TRAIT(is_integral, signed char, true);
    TEST_TRAIT(is_integral, unsigned char, true);
    TEST_TRAIT(is_integral, short, true);
    TEST_TRAIT(is_integral, unsigned short, true);
    TEST_TRAIT(is_integral, int, true);
    TEST_TRAIT(is_integral, unsigned int, true);
    TEST_TRAIT(is_integral, long, true);
    TEST_TRAIT(is_integral, unsigned long, true);
    TEST_TRAIT(is_integral, float, false);
    TEST_TRAIT(is_integral, double, false);
    TEST_TRAIT(is_integral, TestClass, false);
    TEST_TRAIT(is_integral, int*, false);

    std::cout << "\n=== is_floating_point ===" << std::endl;
    TEST_TRAIT(is_floating_point, float, true);
    TEST_TRAIT(is_floating_point, double, true);
    TEST_TRAIT(is_floating_point, long double, true);
    TEST_TRAIT(is_floating_point, int, false);
    TEST_TRAIT(is_floating_point, bool, false);
    TEST_TRAIT(is_floating_point, TestClass, false);
    TEST_TRAIT(is_floating_point, const float, true);
    TEST_TRAIT(is_floating_point, volatile double, true);

    std::cout << "\n=== is_array ===" << std::endl;
    TEST_TRAIT(is_array, int[], true);
    TEST_TRAIT(is_array, int[5], true);
    TEST_TRAIT(is_array, char[], true);
    TEST_TRAIT(is_array, TestClass[10], true);
    TEST_TRAIT(is_array, int*, false);
    TEST_TRAIT(is_array, int, false);
    TEST_TRAIT(is_array, TestClass, false);

    std::cout << "\n=== is_pointer ===" << std::endl;
    TEST_TRAIT(is_pointer, int*, true);
    TEST_TRAIT(is_pointer, const int*, true);
    TEST_TRAIT(is_pointer, volatile int*, true);
    TEST_TRAIT(is_pointer, TestClass*, true);
    TEST_TRAIT(is_pointer, void*, true);
    TEST_TRAIT(is_pointer, int, false);
    TEST_TRAIT(is_pointer, int&, false);
    TEST_TRAIT(is_pointer, int[5], false);
    TEST_TRAIT(is_pointer, void (*)(), true);

    std::cout << "\n=== is_lvalue_reference ===" << std::endl;
    TEST_TRAIT(is_lvalue_reference, int&, true);
    TEST_TRAIT(is_lvalue_reference, const int&, true);
    TEST_TRAIT(is_lvalue_reference, TestClass&, true);
    TEST_TRAIT(is_lvalue_reference, int, false);
    TEST_TRAIT(is_lvalue_reference, int*, false);
    TEST_TRAIT(is_lvalue_reference, int[5], false);

    std::cout << "\n=== is_member_object_pointer ===" << std::endl;
    TEST_TRAIT(is_member_object_pointer, int TestClass::*, true);
    TEST_TRAIT(is_member_object_pointer, float TestClass::*, true);
    TEST_TRAIT(is_member_object_pointer, TestClass TestClass::*, true);
    TEST_TRAIT(is_member_object_pointer, void (TestClass::*)(), false);
    TEST_TRAIT(is_member_object_pointer, int*, false);
    TEST_TRAIT(is_member_object_pointer, int, false);

    std::cout << "\n=== is_member_function_pointer ===" << std::endl;
    TEST_TRAIT(is_member_function_pointer, void (TestClass::*)(), true);
    TEST_TRAIT(is_member_function_pointer, int (TestClass::*)(int), true);
    TEST_TRAIT(is_member_function_pointer, int TestClass::*, false);
    TEST_TRAIT(is_member_function_pointer, void (*)(), false);
    TEST_TRAIT(is_member_function_pointer, int, false);

    std::cout << "\n=== is_enum ===" << std::endl;
    TEST_TRAIT(is_enum, TestEnum, true);
    TEST_TRAIT(is_enum, int, false);
    TEST_TRAIT(is_enum, TestClass, false);
    TEST_TRAIT(is_enum, TestUnion, false);

    std::cout << "\n=== is_union ===" << std::endl;
    TEST_TRAIT(is_union, TestUnion, true);
    TEST_TRAIT(is_union, TestClass, false);
    TEST_TRAIT(is_union, TestEnum, false);
    TEST_TRAIT(is_union, int, false);

    std::cout << "\n=== is_class ===" << std::endl;
    TEST_TRAIT(is_class, TestClass, true);
    TEST_TRAIT(is_class, int, false);
    TEST_TRAIT(is_class, TestEnum, false);
    TEST_TRAIT(is_class, TestUnion, false);
    TEST_TRAIT(is_class, char*, false);

    std::cout << "\n=== is_function ===" << std::endl;
    TEST_TRAIT(is_function, void(), true);
    TEST_TRAIT(is_function, int(int), true);
    TEST_TRAIT(is_function, void(*)(int), false);
    TEST_TRAIT(is_function, int, false);
    TEST_TRAIT(is_function, TestClass, false);
    TEST_TRAIT(is_function, int*, false);

    std::cout << "\n*********************************************************" << std::endl;
    if (error_num == 0) {
        std::cout << "TEST SUCCESS! " << error_num << " error" << std::endl;
    } else {
        std::cout << "TEST FAIL! " << error_num << " errors" << std::endl;
    }
    std::cout << "*********************************************************\n" << std::endl;
    std::cout << "======== END ========\n\n" << std::endl;

    std::cout << "test_cpp98_error_number: " << error_num << std::endl;
    
    return 0;
}
