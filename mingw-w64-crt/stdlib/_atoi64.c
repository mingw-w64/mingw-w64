/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_IMPL_FUNCNAME _atoi64
#define STR10TOINT_IMPL_TYPE     __int64
#define STR10TOINT_IMPL_CHARTYPE char
#define STR10TOINT_IMPL_STRTOINT _strtoi64
/**
 * Define `atoll` as an alias for `_atoi64`.
 */
#define STR10TOINT_IMPL_ALIAS      atoll
#define STR10TOINT_IMPL_ALIAS_TYPE long long
#include "str10toint-impl.c"
