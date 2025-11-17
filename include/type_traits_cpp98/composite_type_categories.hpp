/**
 * @file        composite_type_categories.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       @b Provide "Composite type categories"
 * 
 * @include     "_config.hpp"
 *              "helper_classes.hpp"
 * 
 * @note
 *              template<class T> struct is_reference;
 *              template<class T> struct is_arithmetic;
 *              template<class T> struct is_fundamental;
 *              template<class T> struct is_object;
 *              template<class T> struct is_scalar;
 *              template<class T> struct is_compound;
 *              template<class T> struct is_member_pointer;
 *
 *              <https://en.cppreference.com/w/cpp/header/type_traits.html#Composite_type_categories>
 */

#ifndef TYPE_TRAITS_CPP98_COMPOSITE_TYPE_CATEGORIES_HPP__
#define TYPE_TRAITS_CPP98_COMPOSITE_TYPE_CATEGORIES_HPP__
# include "type_traits_cpp98/_config.hpp"
# include "type_traits_cpp98/helper_classes.hpp"
# include "type_traits_cpp98/_undocumented_traits.hpp"

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

  /// is_reference
  template <typename T>
  struct is_reference
  : public false_type { };

  template <typename T>
  struct is_reference<T&>
  : public true_type { };

# if __cplusplus >= 201103
  template <typename T>
  struct is_reference<T&&>
  : public true_type { };
# endif // __cplusplus >= 201103

  /// is_arithmetic
  template <typename T>
  struct is_arithmetic
  : public bool_constant<is_integral<T>::value 
    || is_floating_point<T>::value>::type { };

  /// is_fundamental
  template <typename T>
  struct is_fundamental
  : public bool_constant<is_arithmetic<T>::value 
    || is_void<T>::value || __is_null_pointer<T>::value>::type { };

  // __is_member_pointer_helper
  template <typename T>
  struct __is_member_pointer_helper
  : public false_type { };

  template <typename T, typename C>
  struct __is_member_pointer_helper<T C::*>
  : public true_type { };

  /// is_member_pointer
  template <typename T>
  struct is_member_pointer
  : public __is_member_pointer_helper<
    typename __remove_cv<T>::type
  >::type { };

  /// is_scalar
  template <typename T>
  struct is_scalar
  : public bool_constant<is_arithmetic<T>::value
    || is_enum<T>::value || is_pointer<T>::value
    || is_member_pointer<T>::value
    || __is_null_pointer<T>::value>::type { };

  /// is_object
  template <typename T>
  struct is_object
  : public bool_constant< 
    !( is_function<T>::value || is_reference<T>::value || is_void<T>::value )
  >::type { };

  /// is_compound
  template <typename T>
  struct is_compound
  : public bool_constant<!is_fundamental<T>::value>::type
  { };


}


#endif // TYPE_TRAITS_CPP98_COMPOSITE_TYPE_CATEGORIES_HPP__
