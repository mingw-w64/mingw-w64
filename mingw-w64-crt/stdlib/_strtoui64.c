/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STRTOINT_IMPL_FUNCNAME _strtoui64
#define STRTOINT_IMPL_TYPE     unsigned __int64
#define STRTOINT_IMPL_TYPE_MIN _UI64_MIN
#define STRTOINT_IMPL_TYPE_MAX _UI64_MAX
/**
 * Define `strtoull` as an alias for `_strtoui64`.
 */
#define STRTOINT_IMPL_ALIAS_LL      strtoull
#define STRTOINT_IMPL_ALIAS_LL_TYPE unsigned long long
/**
 * Define `strtoumax` as an alias for `_strtoui64`.
 */
#define STRTOINT_IMPL_ALIAS_INTMAX      strtoumax
#define STRTOINT_IMPL_ALIAS_INTMAX_TYPE uintmax_t
#include "strtoint-impl.c"
