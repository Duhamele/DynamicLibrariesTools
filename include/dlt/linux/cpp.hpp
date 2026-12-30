#ifndef DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP
#define DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP
#if __cplusplus
#include <string>
#define __glibcxx_reflection 202506L
#include <algorithm>
#include <cassert>
#include <meta>
#include <stdfloat>
#if __cplusplus >= 202400L // is provisional
consteval char number_to_char(int number)
{
    switch (number)
    {
    case 0:
        return '0';
    case 1:
        return '1';
    case 2:
        return '2';
    case 3:
        return '3';
    case 4:
        return '4';
    case 5:
        return '5';
    case 6:
        return '6';
    case 7:
        return '7';
    case 8:
        return '8';
    case 9:
        return '9';
    default:
        throw std::invalid_argument("invalid number");
    }
}





namespace dlt::ats
{
    //Déclare interne

    /**
     *
     * @param info_type a symbol
     * @return the mangle symbol
     */
    [[nodiscard]] consteval std::string_view mangled_name(std::meta::info info_type);
    /**
     *
     * @param info_type
     * @return if it has a qualifiers
     * @warning restrict C99 and extended-qualifier not detected
     */
    [[nodiscard]] consteval bool has_qualified_type(std::meta::info info_type);
    /**
     *
     * @param info_type
     * @return if is builtin_type in Itanium C++ ABI
     */
    [[nodiscard]] consteval bool is_builtin_type(std::meta::info info_type);
    /**
     *
     * @param info_type
     * @return
     */
    [[nodiscard]] consteval std::string builtin_type(std::meta::info info_type);

    [[nodiscard]] consteval std::string qualified_type(std::meta::info info_type);


    [[nodiscard]] consteval std::string function_type(std::meta::info info_type);

    [[nodiscard]] consteval std::string class_enum_type(std::meta::info info_type);

    [[nodiscard]] consteval std::string array_type(std::meta::info info_type);
    [[nodiscard]] consteval std::string pointer_to_member_type(std::meta::info info_type);
    [[nodiscard]] consteval std::string template_param(std::meta::info info_type);
    [[nodiscard]] consteval std::string decltype_(std::meta::info info_type);
    [[nodiscard]] consteval std::string_view name_complete(std::meta::info info_type);
    [[nodiscard]] consteval std::string symbol_identifier(std::string_view name);


    // Tool
    [[nodiscard]]  consteval std::string_view concat(
    std::string_view a,
    std::string_view b
) {
        std::string result(a);
        result.append(b);
        return  {std::define_static_string(result),result.size()};
    }
    consteval std::string_view to_string(int a)
    {

        std::string output;

        do
        {
            char b=number_to_char(a % 10);
            output =concat( std::string(&b,1),output);
            a /= 10;
        }
        while (a > 0);


        return {std::define_static_string(output),output.size()};
    }

    template<std::meta::info info_type>
    [[nodiscard]] consteval auto extended_qualifier();



    consteval std::string_view mangled_name(std::meta::info info)
    {
        if (std::meta::has_c_language_linkage(info))
        {
            std::string output=std::string(std::meta::identifier_of(info));
            return {std::define_static_string(output),output.size()};
        }
        std::string output="_Z";
        if (std::meta::is_function(info))
        {
            output+=name_complete(info);//TODO Ok?No
        }


        return {std::define_static_string(output),output.size()};
    }

    consteval bool has_qualified_type(std::meta::info info_type)
    {
//TODO detect restrict and extended-qualifier
        return std::meta::is_const_type(info_type) || std::meta::is_volatile_type(info_type);
    }
    consteval bool is_builtin_type(std::meta::info info_type)
    {
        return std::meta::is_same_type(info_type,^^void)||
            std::meta::is_same_type(info_type,^^wchar_t)||
            std::meta::is_same_type(info_type,^^bool)||
            std::meta::is_same_type(info_type,^^char)||
            std::meta::is_same_type(info_type,^^signed char)||
            std::meta::is_same_type(info_type,^^unsigned char)||
            std::meta::is_same_type(info_type,^^short)||
            std::meta::is_same_type(info_type,^^unsigned short)||
            std::meta::is_same_type(info_type,^^int)||
            std::meta::is_same_type(info_type,^^unsigned int)||
            std::meta::is_same_type(info_type,^^long)||
            std::meta::is_same_type(info_type,^^unsigned long)||
            std::meta::is_same_type(info_type,^^long long)||
            std::meta::is_same_type(info_type,^^unsigned long long)||
            std::meta::is_same_type(info_type,^^__int128)||
            std::meta::is_same_type(info_type,^^unsigned __int128)||
            std::meta::is_same_type(info_type,^^float)||
            std::meta::is_same_type(info_type,^^double)||
            std::meta::is_same_type(info_type,^^long double)||

            std::meta::is_same_type(info_type,^^__float128)||
            //std::meta::is_same_type(info_type,^^...)||
            //TODO find ::= Dd # IEEE 754r decimal floating point (64 bits)
            // ::= De # IEEE 754r decimal floating point (128 bits)
            // ::= Df # IEEE 754r decimal floating point (32 bits)
            // ::= Dh # IEEE 754r half-precision floating point (16 bits)
            // ::= DF <number> _ # ISO/IEC TS 18661 binary floating point type _FloatN (N bits), C++23 std::floatN_t
            // ::= DF <number> x # IEEE extended precision formats, C23 _FloatNx (N bits)
            std::meta::is_same_type(info_type,^^std::bfloat16_t)||
            std::meta::is_same_type(info_type,^^char32_t)||
            std::meta::is_same_type(info_type,^^char16_t)||
            std::meta::is_same_type(info_type,^^char8_t)||
            //std::meta::is_same_type(info_type,^^auto)||
            //std::meta::is_same_type(info_type,^^decltype(auto))||
            std::meta::is_same_type(info_type,^^std::nullptr_t)||
            std::meta::is_same_type(info_type,^^decltype(nullptr));
            //TODO detected
            // ::= [DS] DA  # N1169 fixed-point [_Sat] T _Accum
            // ::= [DS] DR  # N1169 fixed-point [_Sat] T _Fract
            // ::= u <source-name> [<template-args>] # vendor extended type


    }
    consteval std::string builtin_type(std::meta::info info_type)
    {

        if (std::meta::is_same_type(info_type, ^^void))
            return "v";
        else if (std::meta::is_same_type(info_type, ^^wchar_t))
            return "w";
        else if (std::meta::is_same_type(info_type, ^^bool))
            return "b";
        else if (std::meta::is_same_type(info_type, ^^char))
            return "c";
        else if (std::meta::is_same_type(info_type, ^^signed char))
            return "a";
        else if (std::meta::is_same_type(info_type, ^^unsigned char))
            return "h";
        else if (std::meta::is_same_type(info_type, ^^short))
            return "s";
        else if (std::meta::is_same_type(info_type, ^^unsigned short))
            return "t";
        else if (std::meta::is_same_type(info_type, ^^int))
            return "i";
        else if (std::meta::is_same_type(info_type, ^^unsigned int))
            return "j";
        else if (std::meta::is_same_type(info_type, ^^long))
            return "l";
        else if (std::meta::is_same_type(info_type, ^^unsigned long))
            return "m";
        else if (std::meta::is_same_type(info_type, ^^long long))
            return "x";
        else if (std::meta::is_same_type(info_type, ^^unsigned long long))
            return "y";
        else if (std::meta::is_same_type(info_type, ^^__int128))
            return "n";
        else if (std::meta::is_same_type(info_type, ^^unsigned __int128))
            return "o";
        else if (std::meta::is_same_type(info_type, ^^float))
            return "f";
        else if (std::meta::is_same_type(info_type, ^^double))
            return "d";
        else if (std::meta::is_same_type(info_type, ^^long double))
            return "e";
        else if (std::meta::is_same_type(info_type, ^^__float128))
            return "g";
        else if (std::meta::is_same_type(info_type, ^^std::bfloat16_t))
            return "DF16b";
        else if (std::meta::is_same_type(info_type, ^^char32_t))
            return "Di";
        else if (std::meta::is_same_type(info_type, ^^char16_t))
            return "Ds";
        else if (std::meta::is_same_type(info_type, ^^char8_t))
            return "Du";
        // else if (std::meta::is_same_type(info_type, ^^auto))
        //     return "Da";
        // else if (std::meta::is_same_type(info_type, ^^decltype(auto)))
        //     return "Dc";
        else if (std::meta::is_same_type(info_type, ^^std::nullptr_t))
            return "Dn";
        else
            throw std::invalid_argument("Unknown type");

    }





    consteval std::string type(std::meta::info info_type)
    {
        std::string output="";
        if (!std::meta::is_type(info_type))
            throw "Error :";
        if (std::meta::is_type_alias(info_type))
            return type(std::meta::dealias(info_type));
        if (is_builtin_type(info_type))
            return builtin_type(info_type);
        if (has_qualified_type(info_type))
            return qualified_type(info_type);
        if (std::meta::is_function_type(info_type))
            return function_type(info_type);
        if (std::meta::is_class_type(info_type)||std::meta::is_enum_type(info_type))
            return class_enum_type(info_type);
        if (std::meta::is_array_type(info_type))
            return array_type(info_type);
        if (std::meta::is_member_pointer_type(info_type))
            return pointer_to_member_type(info_type);
        //TODO template param and template template param, decltype
        //
        //if ()

        if (std::meta::is_pointer_type(info_type))
        {
            output+="P";
            info_type=std::meta::remove_pointer(info_type);
            output+=type(info_type);
            return output;
        }
        if (std::meta::is_lvalue_reference_type(info_type))
        {
            output+="R";
            info_type=std::meta::remove_reference(info_type);
            output+=type(info_type);
            return output;
        }
        if (std::meta::is_rvalue_reference_type(info_type))
        {
            output+="O";
            info_type=std::meta::remove_reference(info_type);
            output+=type(info_type);
            return output;
        }
        //TODO Complex pair and imaginary substitution




        return "";

    }

    consteval  std::string qualified_type(std::meta::info info_type)
    {
        std::string output="";



        //CV qualified
        if (std::meta::is_volatile_type(info_type))
        {
            output+="V";
            info_type=std::meta::remove_volatile(info_type);
        }


        if (std::meta::is_const_type(info_type))
        {
            output+="K";
            info_type=std::meta::remove_const(info_type);

        }
        output+=type(info_type);
        return output;
    }

    consteval std::string symbol_identifier(std::string_view name)
    {
        int length=name.length();
        std::string output=std::string(to_string(length));
        output+=name;
        return output;
    }
    consteval std::string_view name_complete(std::meta::info info_type)
    {
        std::string output=symbol_identifier(std::meta::identifier_of(info_type));

        while (std::meta::has_parent(info_type) && std::meta::parent_of(info_type)!=^^::)
        {
            info_type=std::meta::dealias(std::meta::parent_of(info_type));
            if (!std::meta::has_identifier(info_type))
            {
                throw std::meta::exception(
            std::string("f attend un type, reçu : ")
                + std::string(std::meta::display_string_of(info_type)),
            info_type);
            }
            output=concat(symbol_identifier(std::meta::identifier_of(info_type)),output);
        }
        return {std::define_static_string(output),output.size()};
    }


}



#endif


#endif

#endif // DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP