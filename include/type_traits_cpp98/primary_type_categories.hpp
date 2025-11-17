/**
 * @file        primary_type_categories.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       @b Provide "Primary type categories"
 * 
 * @include     "_config.hpp"
 *              "helper_classes.hpp"
 * 
 * @note
 *              template<class T> struct is_void;
 *              template<class T> struct is_integral;
 *              template<class T> struct is_floating_point;
 *              template<class T> struct is_array;
 *              template<class T> struct is_pointer;
 *              template<class T> struct is_lvalue_reference;
 *              template<class T> struct is_member_object_pointer;
 *              template<class T> struct is_member_function_pointer;
 *              template<class T> struct is_enum; ( @b need-compiler )
 *              template<class T> struct is_union; ( @b need-compiler )
 *              template<class T> struct is_class; ( @b need-compiler ) ( @b compromise )
 *              template<class T> struct is_function;
 * 
 *              (undocumented)
 *              template<class T> struct __is_null_pointer (always false in C++98)
 * 
 *              (undocumented)
 *              template<class T> struct __is_rvalue_reference (always false in C++98)
 * 
 *              (undocumented)
 *              template<class T> struct __add_reference; (add & in C++98, keep && in C++11)
 * 
 *              (undocumented)
 *              struct *_helper (All these end with `_helper` is for private use only.)
 * 
 *              <https://en.cppreference.com/w/cpp/header/type_traits.html#Primary_type_categories>
 */

#ifndef TYPE_TRAITS_CPP98_PRIMARY_TYPE_CATEGORIES_HPP__
#define TYPE_TRAITS_CPP98_PRIMARY_TYPE_CATEGORIES_HPP__
# include "type_traits_cpp98/_config.hpp"
# include "type_traits_cpp98/helper_classes.hpp"

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

  // __is_void_helper
  template <typename T>
  struct __is_void_helper : public false_type
  { };

  template <>
  struct __is_void_helper<void> : public true_type
  { };

  /// is_void
  template <typename T>
  struct is_void 
  : public __is_void_helper<typename __remove_cv<T>::type>
  { };

  // __is_integral_helper
  template <typename T>
  struct __is_integral_helper : public false_type
  { };

  template <>
  struct __is_integral_helper<bool> : public true_type
  { };

  template <>
  struct __is_integral_helper<char> : public true_type
  { };

  template <>
  struct __is_integral_helper<signed char> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned char> : public true_type
  { };

# if TYPE_TRAITS_CPP98_USE__WCHART != 0

  template <>
  struct __is_integral_helper<wchar_t> : public true_type
  { };

# endif // TYPE_TRAITS_CPP98_USE__WCHART != 0

  template <>
  struct __is_integral_helper<short> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned short> : public true_type
  { };

  template <>
  struct __is_integral_helper<int> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned int> : public true_type
  { };

  template <>
  struct __is_integral_helper<long> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned long> : public true_type
  { };

# if __cplusplus >= 202002L
  // char8_t

  template <>
  struct __is_integral_helper<char8_t> : public true_type
  { };

# endif // __cplusplus >= 202002L

# if __cplusplus >= 201103L
  // char16_t, char32_t

  template <>
  struct __is_integral_helper<char16_t> : public true_type
  { };

  template <>
  struct __is_integral_helper<char32_t> : public true_type
  { };

# endif // __cplusplus >= 201103L

# if defined(__GNUC__) || __cplusplus >= 201103L
  // long long, unsigned long long

  template <>
  struct __is_integral_helper<long long> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned long long> : public true_type
  { };

# endif // defined(__GNUC__) || __cplusplus >= 201103L

# if defined(__GLIBCXX_TYPE_INT_N_0)
  template <>
  struct __is_integral_helper<__GLIBCXX_TYPE_INT_N_0> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned __GLIBCXX_TYPE_INT_N_0> : public true_type
  { };
# endif // defined(__GLIBCXX_TYPE_INT_N_0)

# if defined(__GLIBCXX_TYPE_INT_N_1)
  template <>
  struct __is_integral_helper<__GLIBCXX_TYPE_INT_N_1> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned __GLIBCXX_TYPE_INT_N_1> : public true_type
  { };
# endif // defined(__GLIBCXX_TYPE_INT_N_1)

# if defined(__GLIBCXX_TYPE_INT_N_2)
  template <>
  struct __is_integral_helper<__GLIBCXX_TYPE_INT_N_2> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned __GLIBCXX_TYPE_INT_N_2> : public true_type
  { };
# endif // defined(__GLIBCXX_TYPE_INT_N_2)

# if defined(__GLIBCXX_TYPE_INT_N_3)
  template <>
  struct __is_integral_helper<__GLIBCXX_TYPE_INT_N_3> : public true_type
  { };

  template <>
  struct __is_integral_helper<unsigned __GLIBCXX_TYPE_INT_N_3> : public true_type
  { };
# endif // defined(__GLIBCXX_TYPE_INT_N_3)

  /// is_integral
  template <typename T>
  struct is_integral
  : public __is_integral_helper<typename __remove_cv<T>::type>::type
  { };


  // __is_floating_point_helper
  template <typename T>
  struct __is_floating_point_helper : public false_type
  { };

  template <>
  struct __is_floating_point_helper<float> : public true_type
  { };

  template <>
  struct __is_floating_point_helper<double> : public true_type
  { };

  template <>
  struct __is_floating_point_helper<long double> : public true_type
  { };

#ifdef __STDCPP_FLOAT16_T__
  template <>
  struct __is_floating_point_helper<_Float16> : public true_type
  { };
#endif

#ifdef __STDCPP_FLOAT32_T__
  template <>
  struct __is_floating_point_helper<_Float32> : public true_type
  { };
#endif

#ifdef __STDCPP_FLOAT64_T__
  template <>
  struct __is_floating_point_helper<_Float64> : public true_type
  { };
#endif

#ifdef __STDCPP_FLOAT128_T__
  template <>
  struct __is_floating_point_helper<_Float128> : public true_type
  { };
#endif

#ifdef __STDCPP_BFLOAT16_T__
  template <>
  struct __is_floating_point_helper<decltype(0.0bf16)> : public true_type
  { };
#endif

#if !defined(__STRICT_ANSI__) && defined(_GLIBCXX_USE_FLOAT128)
  template <>
  struct __is_floating_point_helper<__float128> : public true_type
  { };
#endif

  /// is_floating_point
  template <typename T>
  struct is_floating_point 
  : public __is_floating_point_helper<
    typename __remove_cv<T>::type
  >::type { };

  /// is_array
  template <typename T>
  struct is_array : public false_type
  { };

  template <typename T>
  struct is_array<T[]> : public true_type
  { };

  template <typename T, std::size_t S>
  struct is_array<T[S]> : public true_type
  { };

  /// is_enum
# if TYPE_TRAITS_CPP98_USE__IS_ENUM != 0
  template <typename T>
  struct is_enum : public bool_constant<__is_enum(T)>::type
  { };
# else
  template <typename T>
  struct is_enum : public false_type
  { };
# endif

  /// is_union
# if TYPE_TRAITS_CPP98_USE__IS_UNION != 0
  template <typename T>
  struct is_union : public bool_constant<__is_union(T)>::type
  { };
# else
  template <typename T>
  struct is_union : public false_type
  { };
# endif

  /// is_class
# if TYPE_TRAITS_CPP98_USE__IS_CLASS != 0
  template <typename T>
  struct is_class : public bool_constant<__is_class(T)>::type
  { };
# else
  template <typename T>
  struct __is_class_helper
  {
    typedef char        yes[1];
    typedef char        no[2];

    template <typename U>
    static yes& check(void (U::*) (void));

    template <typename U>
    static no& check(...);

    TYPE_TRAITS_CPP98_CONSTEXPRV
    static bool value = sizeof(check<T>(0)) == sizeof(yes);
  };

  template <typename T>
  struct is_class
  : public bool_constant<
    __is_class_helper<T>::value && !is_union<T>::value
  >::type { };
# endif

# if defined(_MSC_VER)
 #pragma warning(push)
 #pragma warning(disable: 4180) // Suppress warning
# endif // defined(_MSC_VER)

  /// is_function
  template <typename T>
  struct is_function 
  : public bool_constant<!__is_const_<const T>::value>::type
  { };

# if defined(_MSC_VER)
 #pragma warning(pop)
# endif // defined(_MSC_VER)

  template <typename T>
  struct is_function<T&> : public false_type
  { };

# if __cplusplus >= 201103L
  template <typename T>
  struct is_function<T&&> : public false_type
  { };
# endif

  /// is_pointer
  template <typename T>
  struct is_pointer
  : public false_type { };
 
  template <typename T>
  struct is_pointer<T*>
  : public true_type { };

  template <typename T>
  struct is_pointer<T* const>
  : public true_type { };

  template <typename T>
  struct is_pointer<T* volatile>
  : public true_type { };

  template <typename T>
  struct is_pointer<T* const volatile>
  : public true_type { };

  /// is_lvalue_reference
  template <typename T>
  struct is_lvalue_reference
  : public false_type { };

  template <typename T>
  struct is_lvalue_reference<T&>
  : public true_type { };

  /// is_rvalue_reference
  template <typename T>
  struct is_rvalue_reference
  : public false_type { };

# if __cplusplus >= 201103L
  template <typename T>
  struct is_rvalue_reference<T&&>
  : public true_type { };
# endif // __cplusplus >= 201103L

  // __is_member_object_pointer_helper
  template <typename T>
  struct __is_member_object_pointer_helper
  : public false_type { };

  template <typename T, typename U>
  struct __is_member_object_pointer_helper<T U::*>
  : public bool_constant<!is_function<T>::value>::type { };

  /// is_member_object_pointer
  template <typename T>
  struct is_member_object_pointer
  : public __is_member_object_pointer_helper<typename __remove_cv<T>::type>::type
  { };

  // __is_member_function_pointer_helper
  template <typename T>
  struct __is_member_function_pointer_helper
  : public false_type { };

  template <typename T, typename U>
  struct __is_member_function_pointer_helper<T U::*>
  : public is_function<T> { };

  /// is_member_function_pointer
  template <typename T>
  struct is_member_function_pointer
  : public __is_member_function_pointer_helper<typename __remove_cv<T>::type>::type
  { };

/**
 * @cond undocumented
 * @{
 */

  // __is_null_pointer
  template <typename T>
  struct __is_null_pointer : public false_type {};

#if __cplusplus >= 201103L
  template <>
  struct __is_null_pointer<std::nullptr_t>
  : public true_type { };

  template <>
  struct __is_null_pointer<const std::nullptr_t>
  : public true_type { };

  template <>
  struct __is_null_pointer<volatile std::nullptr_t>
  : public true_type { };

  template <>
  struct __is_null_pointer<const volatile std::nullptr_t>
  : public true_type { };

#endif // __cplusplus >= 201103L

  // __is_rvalue_reference
  template <typename T>
  struct __is_rvalue_reference
  : public false_type { };

#if __cplusplus >= 201103L
  template <typename T>
  struct __is_rvalue_reference<T&&>
  : public true_type { };
#endif // __cplusplus >= 201103L

  // __add_reference_helper
  template <typename T, bool not_void>
  struct __add_reference_helper
  { typedef T type; };

  template <typename T>
  struct __add_reference_helper<T, true>
  { typedef T& type; };

  template <typename T>
  struct __add_reference_helper<T&, true>
  { typedef T& type; };

#if __cplusplus >= 201103L
  template <typename T>
  struct __add_reference_helper<T&&, true>
  { typedef T&& type; };
#endif // __cplusplus >= 201103L

  // __add_reference
  template <typename T>
  struct __add_reference
  {
    typedef typename __add_reference_helper<T, !is_void<T>::value>::type type;
  };

/**
 * @}
 * @endcond
 */

}

#endif // TYPE_TRAITS_CPP98_PRIMARY_TYPE_CATEGORIES_HPP__


