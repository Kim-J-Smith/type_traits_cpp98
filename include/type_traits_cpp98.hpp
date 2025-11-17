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



#endif // TYPE_TRAITS_CPP98_HPP__
