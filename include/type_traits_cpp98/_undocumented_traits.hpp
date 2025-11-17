/**
 * @file        _undocumented_traits.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       Configure the kim::type_traits
 * 
 * @note        C++98 can use this library.
 */
#ifndef TYPE_TRAITS_CPP98_UNDOCUMENTED_TRAITS_HPP__
#define TYPE_TRAITS_CPP98_UNDOCUMENTED_TRAITS_HPP__
# include <type_traits_cpp98/_config.hpp>
# include <type_traits_cpp98/helper_classes.hpp>

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

    template<bool, class If_true, class If_false> struct __conditional;
    template<bool, class T> struct __enable_if;
    template<class T> struct __is_const_;
    template<class T> struct __remove_cv;
    template<class T> struct __remove_pointer;
    template<class T, class U> struct __and_;
    template<class T, class U> struct __or_;
    template<class T> struct __not_;
    template<class T> struct __is_null_pointer;
    template<class T> struct __is_rvalue_reference;
    template<class T> struct __add_reference;
    template<class T> struct __is_class_or_union;

/**
 * @cond undocumented
 * @{
 */

  // __conditional
  /// Define a member typedef @c type to one of two argument types.
  template <bool Cond, typename If_true, typename If_false>
  struct __conditional
  { typedef If_true type; };

  template <typename If_true, typename If_false>
  struct __conditional<false, If_true, If_false>
  { typedef If_false type; };

  // __enable_if
  template <bool, typename T = void>
  struct __enable_if {};

  template <typename T>
  struct __enable_if<true, T>
  { typedef T type; };

  // __is_const_
  template <typename T>
  struct __is_const_
  : public false_type { };

  template <typename T>
  struct __is_const_<T const>
  : public true_type { };

  // __remove_cv
  template <typename T>
  struct __remove_cv
  { typedef T type; };

  template <typename T>
  struct __remove_cv<const T>
  { typedef T type; };

  template <typename T>
  struct __remove_cv<volatile T>
  { typedef T type; };

  template <typename T>
  struct __remove_cv<const volatile T>
  { typedef T type; };

  // __remove_pointer_helper
  template <typename T, typename>
  struct __remove_pointer_helper
  { typedef T type; };

  template <typename T, typename U>
  struct __remove_pointer_helper<T, U*>
  { typedef U type; };

  // __remove_pointer
  template <typename T>
  struct __remove_pointer
  : public __remove_pointer_helper<T, typename __remove_cv<T>::type>
  { };

  // __and_
  template <typename T, typename U>
  struct __and_
  : public __conditional<T::value, U, T>::type
  { };

  // __or_
  template <typename T, typename U>
  struct __or_
  : public __conditional<T::value, T, U>::type
  { };

  // __not_
  template <typename T>
  struct __not_
  : public bool_constant<!T::value>::type
  { };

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

    // __is_class_or_union_helper
  template <typename T>
  struct __is_class_or_union_helper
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

  // __is_class_or_union
  template <typename T>
  struct __is_class_or_union
  : public kim::bool_constant<
    __is_class_or_union_helper<T>::value
  >::type { };

/**
 * @}
 * @endcond
 */

}

#endif // TYPE_TRAITS_CPP98_UNDOCUMENTED_TRAITS_HPP__



