/**
 * @file        type_traits_cpp98.hpp
 * 
 * @author      Kim-J-Smith
 * 
 * @date        2025-11-16
 * 
 * @brief       This project try to provide type traits for C++98.
 * 
 * @attention   Copyright (c) 2025 Kim-J-Smith.
 *              All rights reserved.
 * 
 * @copyright   SPDX-License-Identifier: MIT
 * 
 * @note        C++98 can use this library.
 * 
 *              However, there is no `std::decltype` or `std::declval` in C++98,
 *              no variable-parameters template in C++98 ...
 *              So, Some traits are not able to be supported.
 * 
 *              The implementation of some type traits relies on the support of 
 *              the compiler and will be marked at the beginning of the header file 
 *              with ( @b need-compiler );
 * 
 *              for some type traits, the implementation is not perfect and there 
 *              are compromises made based on the standard, and will be marked 
 *              with ( @b compromise ) at the beginning of the header file;
 * 
 *              some type traits are completely unable to be implemented under 
 *              the C++98 standard, and the value of the trait will always be false, 
 *              and will be marked with ( @b always-false ) at the beginning of the 
 *              header file;
 * 
 *              some type traits detect properties that are not supported 
 *              by C++98 (such as rvalue references, nullptr), and this project may 
 *              not provide the standard-required traits.
 * 
 *              MSVC: remember to use `/Zc:__cplusplus`.
 * 
 */

#ifndef TYPE_TRAITS_CPP98_HPP__
#define TYPE_TRAITS_CPP98_HPP__

// config file
#include "type_traits_cpp98/_config.hpp"

// Helper Classes
#include "type_traits_cpp98/helper_classes.hpp"

// Primary type categories
#include "type_traits_cpp98/primary_type_categories.hpp"

// Composite type categories
#include "type_traits_cpp98/composite_type_categories.hpp"

// Type properties
#include "type_traits_cpp98/type_properties.hpp"

// Type relationships
#include "type_traits_cpp98/type_relationships.hpp"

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



  /// @p MUST NEED C++11
# if __cplusplus >= 201103L
  
  template<class T> struct is_null_pointer;
  template<class T> struct is_rvalue_reference;

# endif // __cplusplus >= 201103L



  /// @b Self-Def-Meta-Programming (learn from boost or GCC)

  template<class T> struct is_implicitly_default_constructible;
}

#endif // TYPE_TRAITS_CPP98_HPP__
