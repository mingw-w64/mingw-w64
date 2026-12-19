/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_IMPL_FUNCNAME _wtoi64
#define STR10TOINT_IMPL_TYPE     __int64
#define STR10TOINT_IMPL_CHARTYPE wchar_t
#define STR10TOINT_IMPL_STRTOINT _wcstoi64
/**
 * Define `_wtoll` as an alias for `_wtoi64`.
 */
#define STR10TOINT_IMPL_ALIAS      _wtoll
#define STR10TOINT_IMPL_ALIAS_TYPE long long
#include "str10toint-impl.c"
