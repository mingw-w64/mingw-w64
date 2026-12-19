/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STRTOINT_IMPL_FUNCNAME _wcstoi64
#define STRTOINT_IMPL_TYPE     __int64
#define STRTOINT_IMPL_TYPE_MIN _I64_MIN
#define STRTOINT_IMPL_TYPE_MAX _I64_MAX
#define STRTOINT_IMPL_SIGNED
#define STRTOINT_IMPL_WIDE
/**
 * Define `wcstoll` as an alias for `_wcstoi64`.
 */
#define STRTOINT_IMPL_ALIAS_LL      wcstoll
#define STRTOINT_IMPL_ALIAS_LL_TYPE long long
/**
 * Define `wcstoimax` as an alias for `_wcstoi64`.
 */
#define STRTOINT_IMPL_ALIAS_INTMAX      wcstoimax
#define STRTOINT_IMPL_ALIAS_INTMAX_TYPE intmax_t
#include "strtoint-impl.c"
