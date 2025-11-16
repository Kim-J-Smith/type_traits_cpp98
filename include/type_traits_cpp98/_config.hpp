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
