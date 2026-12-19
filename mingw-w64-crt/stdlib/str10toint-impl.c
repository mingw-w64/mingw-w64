/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <stdlib.h>

/**
 * This file contains common implementation for the following functions:
 *
 * - _wtoi
 * - _wtol
 * - _atoi64, atoll
 * - _wtoi64, _wtoll
 *
 * Functions `_wtoi` and `_wtol` are missing in:
 *
 * - crtdll.dll on Windows NT 3.1
 * - msvcrt10.dll
 *
 * Functions `_atoi64` and `_wtoi64` are available since msvcrt.dll.
 * Functions `atoll` and `_wtoll` are available since msvcr120.dll.
 *
 * Functions `_atoi64` and `atoll` are equivalent; for CRTs where `_atoi64` is
 * available but `atoll` is not, `atoll` is defined as an alias for `_atoi64`.
 *
 * Same applies to `_wtoi64` and `_wtoll`.
 *
 * Before including this file, the following macros must be defined:
 *
 * - STR10TOINT_IMPL_FUNCNAME: function to define, e.g. `_atoi64`
 * - STR10TOINT_IMPL_TYPE: function's return type, e.g. `__int64`
 * - STR10TOINT_IMPL_CHARTYPE: character type function operates on, e.g. `char`
 * - STR10TOINT_IMPL_STRTOINT: conversion function to use, e.g. `_strtoi64`
 *
 * Additionally, the following macros can be defined:
 *
 * STR10TOINT_IMPL_ALIAS: define an alias with given name
 * STR10TOINT_IMPL_ALIAS_TYPE: return type of the alias
 */

#ifndef STR10TOINT_IMPL_FUNCNAME
#error STR10TOINT_IMPL_FUNCNAME must be defined before including str10toint-impl.c
#endif

#ifndef STR10TOINT_IMPL_TYPE
#error STR10TOINT_IMPL_TYPE must be defined before including str10toint-impl.c
#endif

#ifndef STR10TOINT_IMPL_CHARTYPE
#error STR10TOINT_IMPL_CHARTYPE must be defined before including str10toint-impl.c
#endif

#ifndef STR10TOINT_IMPL_STRTOINT
#error STR10TOINT_IMPL_STRTOINT must be defined before including str10toint-impl.c
#endif

STR10TOINT_IMPL_TYPE __cdecl STR10TOINT_IMPL_FUNCNAME (const STR10TOINT_IMPL_CHARTYPE *str) {
  return STR10TOINT_IMPL_STRTOINT (str, NULL, 10);
}

/**
 * Provide import symbol.
 */
STR10TOINT_IMPL_TYPE (__cdecl *__MINGW_IMP_SYMBOL (STR10TOINT_IMPL_FUNCNAME)) (const STR10TOINT_IMPL_CHARTYPE *) = STR10TOINT_IMPL_FUNCNAME;

/**
 * Provide an alias.
 */
#ifdef STR10TOINT_IMPL_ALIAS
#ifndef STR10TOINT_IMPL_ALIAS_TYPE
#error STR10TOINT_IMPL_ALIAS_TYPE must be defined when STR10TOINT_IMPL_ALIAS is defined
#endif

/**
 * Alias for the plain symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (STR10TOINT_IMPL_FUNCNAME))))
STR10TOINT_IMPL_ALIAS_TYPE __cdecl STR10TOINT_IMPL_ALIAS (const STR10TOINT_IMPL_CHARTYPE *);

/**
 * Alias for the import symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (__MINGW_IMP_SYMBOL (STR10TOINT_IMPL_FUNCNAME)))))
extern STR10TOINT_IMPL_ALIAS_TYPE (__cdecl *__MINGW_IMP_SYMBOL (STR10TOINT_IMPL_ALIAS)) (const STR10TOINT_IMPL_CHARTYPE *);
#endif
