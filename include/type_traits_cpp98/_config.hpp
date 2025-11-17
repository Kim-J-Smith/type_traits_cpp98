/**
 * @file        _config.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       Configure the kim::type_traits
 * 
 * @note        C++98 can use this library.
 */

#ifndef TYPE_TRAITS_CPP98_CONFIG_HPP__
#define TYPE_TRAITS_CPP98_CONFIG_HPP__
# include <cstddef>

# if __cplusplus < 199711L
 #error [type_traits_c++98.hpp]: C++ 98 is needed, \
try use -std=c++98 or -std=gnu++98. (-std=c++11 is better)
# endif // < C++98

/**
 * @brief the namespace of this project.
 */
# define TYPE_TRAITS_CPP98_NAMESPACE         kim

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

/**
 * @note    Here is just declarations. 
 *          You can regard the following code as Table of Contents.
 */

  // helper class
  template <typename T, T val> struct integral_constant;
  template <bool val> struct bool_constant;

  // primary type categories
  template<class T> struct is_void;
  // template<class T> struct is_null_pointer;
  template<class T> struct is_integral;
  template<class T> struct is_floating_point;
  template<class T> struct is_array;
  template<class T> struct is_pointer;
  template<class T> struct is_lvalue_reference;
  // template<class T> struct is_rvalue_reference;
  template<class T> struct is_member_object_pointer;
  template<class T> struct is_member_function_pointer;
  template<class T> struct is_enum;
  template<class T> struct is_union;
  template<class T> struct is_class;
  template<class T> struct is_function;

  // composite type categories
  template<class T> struct is_reference;
  template<class T> struct is_arithmetic;
  template<class T> struct is_fundamental;
  template<class T> struct is_object;
  template<class T> struct is_scalar;
  template<class T> struct is_compound;
  template<class T> struct is_member_pointer;

  // type properties
  template<class T> struct is_const;
  template<class T> struct is_volatile;
  template<class T> struct is_trivial;
  template<class T> struct is_trivially_copyable;
  template<class T> struct is_standard_layout;
  template<class T> struct is_empty;
  template<class T> struct is_polymorphic;
  template<class T> struct is_abstract;
  template<class T> struct is_final;
  template<class T> struct is_aggregate;

  template<class T> struct is_signed;
  template<class T> struct is_unsigned;
  template<class T> struct is_bounded_array;
  template<class T> struct is_unbounded_array;
  template<class T> struct is_scoped_enum;

  // template<class T, class... Args> struct is_constructible;
  template<class T> struct is_default_constructible;
  template<class T> struct is_copy_constructible;
  template<class T> struct is_move_constructible;

  template<class T, class U> struct is_assignable;
  template<class T> struct is_copy_assignable;
  template<class T> struct is_move_assignable;
 
  template<class T, class U> struct is_swappable_with;
  template<class T> struct is_swappable;
 
  template<class T> struct is_destructible;
 
  // template<class T, class... Args> struct is_trivially_constructible;
  template<class T> struct is_trivially_default_constructible;
  template<class T> struct is_trivially_copy_constructible;
  template<class T> struct is_trivially_move_constructible;
 
  template<class T, class U> struct is_trivially_assignable;
  template<class T> struct is_trivially_copy_assignable;
  template<class T> struct is_trivially_move_assignable;
  template<class T> struct is_trivially_destructible;
 
  // template<class T, class... Args> struct is_nothrow_constructible;
  template<class T> struct is_nothrow_default_constructible;
  template<class T> struct is_nothrow_copy_constructible;
  template<class T> struct is_nothrow_move_constructible;
 
  template<class T, class U> struct is_nothrow_assignable;
  template<class T> struct is_nothrow_copy_assignable;
  template<class T> struct is_nothrow_move_assignable;
 
  template<class T, class U> struct is_nothrow_swappable_with;
  template<class T> struct is_nothrow_swappable;
 
  template<class T> struct is_nothrow_destructible;
 
  template<class T> struct has_virtual_destructor;
 
  template<class T> struct has_unique_object_representations;
 
  template<class T, class U> struct reference_constructs_from_temporary;
  template<class T, class U> struct reference_converts_from_temporary;

  // type property queries
  template<class T> struct alignment_of;
  template<class T> struct rank;
  template<class T, unsigned I = 0> struct extent;
 
  // type relations
  template<class T, class U> struct is_same;
  template<class Base, class Derived> struct is_base_of;
  template<class Base, class Derived> struct is_virtual_base_of;
  template<class From, class To> struct is_convertible;
  template<class From, class To> struct is_nothrow_convertible;
  template<class T, class U> struct is_layout_compatible;
  template<class Base, class Derived> struct is_pointer_interconvertible_base_of;
 
  // template<class Fn, class... ArgTypes> struct is_invocable;
  // template<class R, class Fn, class... ArgTypes> struct is_invocable_r;
 
  // template<class Fn, class... ArgTypes> struct is_nothrow_invocable;
  // template<class R, class Fn, class... ArgTypes> struct is_nothrow_invocable_r;
 
  // const-volatile modifications
  template<class T> struct remove_const;
  template<class T> struct remove_volatile;
  template<class T> struct remove_cv;
  template<class T> struct add_const;
  template<class T> struct add_volatile;
  template<class T> struct add_cv;



  /// @b Self-Def-Meta-Programming (learn from boost or GCC)


  /// @b Self-Use 
  /// UNDOCUMENTED:

  template<bool Cond, class T> struct __enable_if;
  template<bool Cond, class If_true, class If_false>
  struct __conditional;
  template<class T> struct __is_const_;
  template<class T> struct __remove_cv;
  template<class T> struct __remove_pointer;
  template<class T, class U> struct __and_;
  template<class T, class U> struct __or_;
  template<class T> struct __not_;

  template<class T> struct __is_nullptr;
  template<class T> struct __is_class_or_union;

}

/**
 * @defgroup Qualifier
 * @brief C++98 / C++11
 */
# if __cplusplus >= 201103L
 #define TYPE_TRAITS_CPP98_CONSTEXPRV constexpr
 #define TYPE_TRAITS_CPP98_CONSTEXPRF constexpr
 #define TYPE_TRAITS_CPP98_NOEXCEPT noexcept
# else
 #define TYPE_TRAITS_CPP98_CONSTEXPRV const
 #define TYPE_TRAITS_CPP98_CONSTEXPRF
 #define TYPE_TRAITS_CPP98_NOEXCEPT throw()
# endif // __cplusplus >= 201103L

/**
 * @def TYPE_TRAITS_CPP98_USE__WCHART
 * @brief   If the compiler regard `unsigned short` as `wchar_t`,
 *          this macro will defined as 0 to avoid repeat.
 */
# if defined(__GNUC__) && !defined(_GLIBCXX_USE_WCHAR_T)
 #define TYPE_TRAITS_CPP98_USE__WCHART      0
# elif defined(_MSC_VER) && !defined(_NATIVE_WCHAR_T_DEFINED)
 #define TYPE_TRAITS_CPP98_USE__WCHART      0
# else
 #define TYPE_TRAITS_CPP98_USE__WCHART      1
# endif // TYPE_TRAITS_CPP98_USE__WCHART

/**
 * @defgroup TYPE_TRAITS_CPP98_USE__IS_*
 * @brief check use __is_union __is_enum __is_class or not
 */
# if defined(__GNUC__) && !defined(__clang__) \
    && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ > 3))
 // GCC > 4.3
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     1
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    1
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    1
# elif defined(__clang__) && (__clang_major__ > 3 \
    || (__clang_major__ == 3 && __clang_minor__ > 0))
 // clang > 3.0
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     1
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    1
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    1
# elif defined(_MSC_VER) && _MSC_VER >= 1400
 // MSVC 2005
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     1
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    1
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    1
# elif defined(__INTEL_COMPILER) && __INTEL_COMPILER >= 1300
 // intel compiler 13.0
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     1
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    1
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    1
# elif defined(__EMBARCADERO__) && __EMBARCADERO__ >= 2009
 // Embarcadero C++ Builder 2009
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     1
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    1
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    1
# else
 #define TYPE_TRAITS_CPP98_USE__IS_ENUM     0
 #define TYPE_TRAITS_CPP98_USE__IS_CLASS    0
 #define TYPE_TRAITS_CPP98_USE__IS_UNION    0
# endif // use __is_enum / __is_class / __is_union ?


/**
 * @def TYPE_TRAITS_CPP98_USE__IS_TRIVIAL
 * @brief check use __is_trivial
 */
# if defined(__GNUC__) && !defined(__clang__) \
    && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ > 4))
 // GCC > 3.4
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIAL  1
# elif defined(__clang__) && (__clang_major__ > 2 \
    || (__clang_major__ == 2 && __clang_minor__ > 8))
 // clang > 2.8
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIAL  1
#else
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIAL  0
# endif // use __is_trivial

/**
 * @def TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE
 * @brief check use is_trivially_copyable
 */
# if defined(__GNUC__) && !defined(__clang__) \
    && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ > 8))
 // GCC > 4.8
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE  1
# elif defined(__clang__) && (__clang_major__ > 3 \
    || (__clang_major__ == 3 && __clang_minor__ > 0))
 // clang > 3.0
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE  1
#else
 #define TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE  0
# endif // use is_trivially_copyable

/**
 * @def TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT
 * @brief check use is_standard_layout
 */
# if defined(__GNUC__) && !defined(__clang__) \
    && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ > 5))
 // GCC > 4.5
 #define TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT  1
# elif defined(__clang__) && (__clang_major__ > 3 \
    || (__clang_major__ == 3 && __clang_minor__ > 0))
 // clang > 3.0
 #define TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT  1
#else
 #define TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT  0
# endif // use is_standard_layout

#endif // TYPE_TRAITS_CPP98_CONFIG_HPP__
