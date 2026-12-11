#ifndef DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP
#define DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP
#if __cplusplus
#include <string>
#define __glibcxx_reflection 202506L
#include <meta>
#include <stdfloat>
#if __cplusplus >= 202400L // is provisional


namespace dlt::ats
{
    //Déclare interne

    /**
     *
     * @param info_type a symbol
     * @return the mangle symbol
     */
    [[nodiscard]] consteval auto mangled_name(std::meta::info info_type);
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
    [[nodiscard]] consteval auto builtin_type(std::meta::info info_type);

    [[nodiscard]] consteval  auto qualified_type(std::meta::info info_type);


    [[nodiscard]] consteval auto function_type(std::meta::info info_type);

    [[nodiscard]] consteval auto class_enum_type(std::meta::info info_type);

    [[nodiscard]] consteval auto array_type(std::meta::info info_type);
    [[nodiscard]] consteval auto pointer_to_member_type(std::meta::info info_type);
    [[nodiscard]] consteval auto template_param(std::meta::info info_type);
    [[nodiscard]] consteval auto decltype_(std::meta::info info_type);
    [[nodiscard]] consteval auto name(std::meta::info info_type);






    template<std::meta::info info_type>
    [[nodiscard]] consteval auto extended_qualifier();



    consteval auto mangled_name(std::meta::info info)
    {
        if (std::meta::has_c_language_linkage(info))
        {
            return std::meta::identifier_of(info);
        }
        std::string output="_Z";
        if (std::meta::is_function(info))
        {
            output+=name(info);//TODO Ok?
        }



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
            std::meta::is_same_type(info_type,^^auto)||
            std::meta::is_same_type(info_type,^^decltype(auto))||
            std::meta::is_same_type(info_type,^^std::nullptr_t)||
            std::meta::is_same_type(info_type,^^decltype(nullptr));
            //TODO detected
            // ::= [DS] DA  # N1169 fixed-point [_Sat] T _Accum
            // ::= [DS] DR  # N1169 fixed-point [_Sat] T _Fract
            // ::= u <source-name> [<template-args>] # vendor extended type


    }
    consteval auto builtin_type(std::meta::info info_type)
    {
        switch (info_type)
        {
        case ^^void:
            return "v";
        case ^^wchar_t:
            return "w";
        case ^^bool:
            return "b";
        case ^^char:
            return "c";
        case ^^signed char:
            return "a";
        case ^^unsigned char:
            return "h";
        case ^^short:
            return "s";
        case ^^unsigned short:
            return "t";
        case ^^int:
            return "i";
        case ^^unsigned int:
            return "j";
        case ^^long:
            return "l";
        case ^^unsigned long:
            return "m";
        case ^^long long:
            return "x";
        case ^^unsigned long long:
            return "y";
        case ^^__int128:
            return "n";
        case ^^unsigned __int128:
            return "o";
        case ^^float:
            return "f";
        case ^^double:
            return "d";
        case ^^long double:
            return "e";
        case ^^__float128:
            return "g";
        // case ^^... :
        //     return "z";
        case ^^std::bfloat16_t:
            return "DF16b";
        case ^^char32_t:
            return "Di";
        case ^^char16_t:
            return "Ds";
        case ^^char8_t:
            return "Du";
        case ^^auto:
            return "Da";
        case ^^decltype(auto):
            return "Dc";
        case ^^std::nullptr_t:
            return "Dn";
        default:
            throw std::invalid_argument("Unknown type");
        }
    }





    consteval auto type(std::meta::info info_type)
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

    consteval  auto qualified_type(std::meta::info info_type)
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


    template<std::meta::info info_func>
    consteval auto _symbol_func_without_template_no_use()
    {
        if (std::meta::is_function(info_func)&&!std::meta::is_template(info_func))
            throw "Error ";


        return "";

    }
    template<std::meta::info info_func>
    consteval auto symbol_func_with_template()
    {
        if(std::meta::is_function_template(info_func))
            throw "Error ";
        return "";
    }


    template<std::meta::info info_func>
    consteval auto symbol_func()
    {
        static_assert(std::meta::is_function(info_func));
        if (std::meta::has_c_language_linkage(info_func))
        {
            return std::meta::identifier_of(info_func);
        }
        if (std::meta::is_template(info_func))
        {
            return symbol_func_with_template<info_func>();
        }else
        {
            return  _symbol_func_without_template_no_use<info_func>();
        }
    }
}



#endif


#endif

#endif // DYNAMICLIBRARIESTOOLS_LINUX_CPP_HPP