/**
 * @file        type_relationships.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       @b Provide "Type relationships"
 * 
 * @include     "_config.hpp"
 *              "helper_classes.hpp"
 *              "primary_type_categories.hpp"
 * 
 * @note
 *              template<class T, class U> struct is_same;
 *              template<class Base, class Derived> struct is_base_of;
 *              template<class Base, class Derived> struct is_virtual_base_of;
 *              template<class From, class To> struct is_convertible;
 *              template<class From, class To> struct is_nothrow_convertible;
 *              template<class T, class U> struct is_layout_compatible;
 *              template<class Base, class Derived> struct is_pointer_interconvertible_base_of;
 * 
 *              <https://en.cppreference.com/w/cpp/header/type_traits.html#Type_relationships>
 */
#ifndef TYPE_TRAITS_CPP98_TYPE_RELATIONSHIPS_HPP__
#define TYPE_TRAITS_CPP98_TYPE_RELATIONSHIPS_HPP__
# include "type_traits_cpp98/_config.hpp"
# include "type_traits_cpp98/helper_classes.hpp"
# include "type_traits_cpp98/_undocumented_traits.hpp"
# include "type_traits_cpp98/primary_type_categories.hpp"

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

  /// is_same
  template <typename T, typename U>
  struct is_same : public false_type {};

  template <typename T>
  struct is_same<T, T> : public true_type {};

  // __is_convertible_helper
  template <typename From, typename To, bool is_special, bool not_func>
  struct __is_convertible_helper
  : public kim::is_void<To>::type
  { };

  template <typename From, typename To>
  struct __is_convertible_helper<From, To, false, true>
  {
  private:
    typedef char    yes[1];
    typedef char    no[2];

    template <typename T>
    static T CreateT();

    template <typename To1>
    static int test_impl(To1);

    static int test_var; // just for sizeof

    template<typename From1, typename To1>
    static yes& test(int (*) [sizeof(test_var = test_impl<To1>(CreateT<From1>()))]);

    template<typename, typename>
    static no& test(...);

  public:
    static TYPE_TRAITS_CPP98_CONSTEXPRV
    bool value = sizeof(test<From, To>(0)) == sizeof(yes) ? true : false;
  };

  // Avoid potential compilation or linking errors
  template<typename From, typename To>
  TYPE_TRAITS_CPP98_CONSTEXPRV bool
  __is_convertible_helper<From, To, false, true>::value;

  template <typename From, size_t S, typename To> // T[x] -> T* is right
  struct __is_convertible_helper<From[S], To, false, true>
  : public kim::bool_constant<
    is_pointer<To>::value && (
      is_same<From,
        typename kim::__remove_cv<
          typename kim::__remove_pointer<To>::type
        >::type
      >::value
      || is_void<typename kim::__remove_pointer<To>::type>::value
    )
  >::type { };

  template <typename From, typename To> // T[] -> T* is right
  struct __is_convertible_helper<From[], To, false, true>
  : public kim::bool_constant<
    is_pointer<To>::value && (
      is_same<From,
        typename kim::__remove_cv<
          typename kim::__remove_pointer<To>::type
        >::type
      >::value
      || is_void<typename kim::__remove_pointer<To>::type>::value
    )
  >::type { };

  template <typename From, typename To> // function -> function pointer is right
  struct __is_convertible_helper<From, To, false, false>
  : public kim::bool_constant<
    is_pointer<To>::value
    && is_same<
      From, typename kim::__remove_pointer<To>::type
    >::value
  >::type
  { };

  /// is_convertible
  template <typename From, typename To>
  struct is_convertible
  : public kim::bool_constant<
    kim::__is_convertible_helper<
      From, To,
      is_void<From>::value || is_function<To>::value || is_array<To>::value,
      !is_function<From>::value
    >::value
  >::type
  { };

}

#endif // TYPE_TRAITS_CPP98_TYPE_RELATIONSHIPS_HPP__

