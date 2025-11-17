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
    std::cout << "=== is_reference ===" << std::endl;
    TEST_TRAIT(is_reference, int&, true);
    TEST_TRAIT(is_reference, const int&, true);
    TEST_TRAIT(is_reference, TestClass&, true);
    TEST_TRAIT(is_reference, int, false);
    TEST_TRAIT(is_reference, int*, false);
    TEST_TRAIT(is_reference, void(), false);

    std::cout << "\n=== is_arithmetic ===" << std::endl;
    TEST_TRAIT(is_arithmetic, int, true);
    TEST_TRAIT(is_arithmetic, float, true);
    TEST_TRAIT(is_arithmetic, double, true);
    TEST_TRAIT(is_arithmetic, bool, true);
    TEST_TRAIT(is_arithmetic, char, true);
    TEST_TRAIT(is_arithmetic, TestClass, false);
    TEST_TRAIT(is_arithmetic, int*, false);
    TEST_TRAIT(is_arithmetic, void, false);
    TEST_TRAIT(is_arithmetic, int&, false);

    std::cout << "\n=== is_fundamental ===" << std::endl;
    TEST_TRAIT(is_fundamental, int, true);
    TEST_TRAIT(is_fundamental, float, true);
    TEST_TRAIT(is_fundamental, void, true);
    TEST_TRAIT(is_fundamental, bool, true);
    TEST_TRAIT(is_fundamental, char, true);
    TEST_TRAIT(is_fundamental, TestClass, false);
    TEST_TRAIT(is_fundamental, int*, false);
    TEST_TRAIT(is_fundamental, int&, false);
    TEST_TRAIT(is_fundamental, void*, false);

    std::cout << "\n=== is_member_pointer ===" << std::endl;
    TEST_TRAIT(is_member_pointer, int TestClass::*, true);
    TEST_TRAIT(is_member_pointer, void (TestClass::*)(), true);
    TEST_TRAIT(is_member_pointer, int*, false);
    TEST_TRAIT(is_member_pointer, void (*)(), false);
    TEST_TRAIT(is_member_pointer, int, false);
    TEST_TRAIT(is_member_pointer, TestClass, false);

    std::cout << "\n=== is_scalar ===" << std::endl;
    TEST_TRAIT(is_scalar, int, true);
    TEST_TRAIT(is_scalar, float, true);
    TEST_TRAIT(is_scalar, TestEnum, true);
    TEST_TRAIT(is_scalar, int*, true);
    TEST_TRAIT(is_scalar, void*, true);
    TEST_TRAIT(is_scalar, int TestClass::*, true);
    TEST_TRAIT(is_scalar, int&, false);
    TEST_TRAIT(is_scalar, int[], false);
    TEST_TRAIT(is_scalar, TestClass, false);
    TEST_TRAIT(is_scalar, void(), false);

    std::cout << "\n=== is_object ===" << std::endl;
    TEST_TRAIT(is_object, int, true);
    TEST_TRAIT(is_object, TestClass, true);
    TEST_TRAIT(is_object, TestUnion, true);
    TEST_TRAIT(is_object, TestEnum, true);
    TEST_TRAIT(is_object, int*, true);
    TEST_TRAIT(is_object, int[], true);
    TEST_TRAIT(is_object, void, false);
    TEST_TRAIT(is_object, int&, false);
    TEST_TRAIT(is_object, void(), false);

    std::cout << "\n=== is_compound ===" << std::endl;
    TEST_TRAIT(is_compound, int*, true);
    TEST_TRAIT(is_compound, int&, true);
    TEST_TRAIT(is_compound, TestClass, true);
    TEST_TRAIT(is_compound, int[], true);
    TEST_TRAIT(is_compound, int TestClass::*, true);
    TEST_TRAIT(is_compound, void(), true);
    TEST_TRAIT(is_compound, int, false);
    TEST_TRAIT(is_compound, float, false);
    TEST_TRAIT(is_compound, void, false);
    TEST_TRAIT(is_compound, bool, false);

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
