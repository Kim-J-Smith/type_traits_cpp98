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

}

#endif // TYPE_TRAITS_CPP98_HELPER_CLASSES_HPP__

