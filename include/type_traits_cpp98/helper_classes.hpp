/**
 * @file        helper_classes.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       @b Provide "Helper Classes"
 * 
 * @include     "_config.hpp"
 * 
 * @note
 *              template<class T, T val> struct integral_constant;
 *              template<bool val> struct bool_constant; ( @b compromise )
 * 
 *              type - `true_type`
 *              type - `false_type`
 * 
 *              (undocumented)
 *              template<bool Cond, class If_true, class If_false> 
 *               struct __conditional;
 *
 *              (undocumented)
 *              template<bool Cond, class T> struct __enable_if;
 * 
 *              (undocumented)
 *              template<class T> struct __is_const_;
 * 
 *              (undocumented)
 *              template<class T> struct __remove_cv;
 * 
 *              (undocumented)
 *              template<class T> struct __remove_pointer;
 * 
 *              (undocumented)
 *              template<class T, class U> struct __and_;
 * 
 *              (undocumented)
 *              template<class T, class U> struct __or_;
 * 
 *              (undocumented)
 *              template<class T> struct __not_;
 * 
 *              <https://en.cppreference.com/w/cpp/header/type_traits.html#Helper_Classes>
 */

#ifndef TYPE_TRAITS_CPP98_HELPER_CLASSES_HPP__
#define TYPE_TRAITS_CPP98_HELPER_CLASSES_HPP__
# include "type_traits_cpp98/_config.hpp"

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

  /// integral_constant
  template <typename T, T val>
  struct integral_constant
  {
    static TYPE_TRAITS_CPP98_CONSTEXPRV T       value = val;
    typedef T                                   value_type;
    typedef integral_constant<T, val>           type;

    TYPE_TRAITS_CPP98_CONSTEXPRF
    operator value_type() const TYPE_TRAITS_CPP98_NOEXCEPT
    { return value; }

    TYPE_TRAITS_CPP98_CONSTEXPRF
    value_type operator()() const TYPE_TRAITS_CPP98_NOEXCEPT
    { return value; }
  };

  // Avoid potential compilation or linking errors
  template <typename T, T val>
  TYPE_TRAITS_CPP98_CONSTEXPRV
  T integral_constant<T, val>::value;

  /// true_type
  typedef integral_constant<bool, true>          true_type;

  /// false_type
  typedef integral_constant<bool, false>         false_type;

  /// bool_constant 
  template <bool val>
  struct bool_constant : public integral_constant<bool, val> {};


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

/**
 * @}
 * @endcond
 */

}

#endif // TYPE_TRAITS_CPP98_HELPER_CLASSES_HPP__

