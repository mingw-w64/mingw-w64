/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STRTOINT_IMPL_FUNCNAME _wcstoui64
#define STRTOINT_IMPL_TYPE     unsigned __int64
#define STRTOINT_IMPL_TYPE_MIN _UI64_MIN
#define STRTOINT_IMPL_TYPE_MAX _UI64_MAX
#define STRTOINT_IMPL_WIDE
/**
 * Define `wcstoull` as an alias for `_wcstoui64`.
 */
#define STRTOINT_IMPL_ALIAS_LL      wcstoull
#define STRTOINT_IMPL_ALIAS_LL_TYPE unsigned long long
/**
 * Define `wcstoumax` as an alias for `_wcstoui64`.
 */
#define STRTOINT_IMPL_ALIAS_INTMAX      wcstoumax
#define STRTOINT_IMPL_ALIAS_INTMAX_TYPE uintmax_t
#include "strtoint-impl.c"
