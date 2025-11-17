/**
 * @file        type_properties.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @brief       @b Provide "Type properties"
 * 
 * @include     "_config.hpp"
 *              "helper_classes.hpp"
 *              "primary_type_categories.hpp"
 * 
 * @note
 *              template<class T> struct is_const;
 *              template<class T> struct is_volatile;
 *              template<class T> struct is_trivial; ( @b need-compiler )
 *              template<class T> struct is_trivially_copyable; ( @b need-compiler )
 *              template<class T> struct is_standard_layout; ( @b need-compiler )
 *              template<class T> struct is_empty; ( @b need-compiler ) ( @b compromise )
 *              template<class T> struct is_polymorphic;
 *              template<class T> struct is_abstract;
 *              template<class T> struct is_final;
 *              template<class T> struct is_aggregate;
 * 
 *              template<class T> struct is_default_constructible; ( @b compromise )
 * 
 *              <https://en.cppreference.com/w/cpp/header/type_traits.html#Type_properties>
 */

#ifndef TYPE_TRAITS_CPP98_TYPE_PROPERTIES_HPP__
#define TYPE_TRAITS_CPP98_TYPE_PROPERTIES_HPP__
# include "type_traits_cpp98/_config.hpp"
# include "type_traits_cpp98/helper_classes.hpp"
# include "type_traits_cpp98/_undocumented_traits.hpp"
# include "type_traits_cpp98/primary_type_categories.hpp"
# include "type_traits_cpp98/type_relationships.hpp"

namespace TYPE_TRAITS_CPP98_NAMESPACE
{

  /// is_const
  template <typename T>
  struct is_const
  : public bool_constant<__is_const_<T>::value>::type
  { };

  /// is_volatile
  template <typename T>
  struct is_volatile
  : public false_type { };

  template <typename T>
  struct is_volatile<T volatile>
  : public true_type { };

#if ( TYPE_TRAITS_CPP98_USE__IS_TRIVIAL != 0 )
  /// is_trivial
  /// @deprecated Deprecated in C++26.
  template <typename T>
  struct is_trivial
  : public kim::bool_constant<
    __is_trivial(T)
  >::type { };
#else
  template <typename T>
  struct is_trivial
  : public false_type { };
#endif // TYPE_TRAITS_CPP98_USE__IS_TRIVIAL != 0

#if ( TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE != 0 )
  /// is_trivially_copyable
  template <typename T>
  struct is_trivially_copyable
  : public kim::bool_constant<
    __is_trivially_copyable(T)
  >::type { };
#else
  template <typename T>
  struct is_trivially_copyable
  : public false_type { };
#endif // TYPE_TRAITS_CPP98_USE__IS_TRIVIALLY_COPYABLE != 0

#if ( TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT != 0 )
  /// is_standard_layout
  template <typename T>
  struct is_standard_layout
  : public kim::bool_constant<
    __is_standard_layout(T)
  >::type { };
#else
  template <typename T>
  struct is_standard_layout
  : public false_type { };
#endif // TYPE_TRAITS_CPP98_USE__IS_STANDARD_LAYOUT != 0

  // __is_empty_helper_t1
  template <typename T>
  struct __is_empty_helper_t1 : public T
  {
  public:
    __is_empty_helper_t1();
    int pad[256];
  private:
    // suppress compiler warnings:
    __is_empty_helper_t1(const __is_empty_helper_t1&);
    __is_empty_helper_t1& operator=(const __is_empty_helper_t1&);
  };

  // __is_empty_helper_t2
  struct __is_empty_helper_t2 { int pad[256]; };

  // __is_empty_helper
  template <typename T, bool is_a_class>
  struct __is_empty_helper : public false_type { };

  template <typename T>
  struct __is_empty_helper<T, true>
  : public kim::bool_constant<
    sizeof(__is_empty_helper_t1<T>) == sizeof(__is_empty_helper_t2)
  >::type
  { };

  /// is_empty
  template <typename T>
  struct is_empty
  : public __is_empty_helper<
    T, is_class<T>::value
  >::type
  { };




  // __is_default_constructible_helper
#if defined(__clang__)
  template <typename T, bool not_void>
  struct __is_default_constructible_helper
  : public kim::bool_constant<
    is_scalar<T>::value
  >::type { };
#else
  template <typename T, bool not_void>
  struct __is_default_constructible_helper
  {
    typedef char        yes[1];
    typedef char        no[2];

    template <typename U>
    static yes& check(int (*) [sizeof((U()))]);

    template <typename U>
    static no& check(...);

    static const bool value = sizeof(check<T>(0)) == sizeof(yes);
  };
#endif

  // void : false
  template <typename T>
  struct __is_default_constructible_helper<T, false>
  : public false_type { };

  // T[S] -> T
  template <typename T, size_t S>
  struct __is_default_constructible_helper<T[S], true>
  : public __is_default_constructible_helper<T, true> { };

  // T[] : false
  template <typename T>
  struct __is_default_constructible_helper<T[], true>
  : public false_type { };

  // T&& and T& : false
  template <typename T>
  struct __is_default_constructible_helper<T&, true>
  : public false_type { };

#if __cplusplus >= 201103L
  template <typename T>
  struct __is_default_constructible_helper<T&&, true>
  : public false_type { };
#endif // __cplusplus >= 201103L

  /// is_default_constructible
  template <typename T>
  struct is_default_constructible
  : public kim::bool_constant<
    __is_default_constructible_helper<
      typename kim::__remove_cv<T>::type, !is_void<T>::value
    >::value
  >::type
  { };

}

#endif // TYPE_TRAITS_CPP98_TYPE_PROPERTIES_HPP__

