/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_TEST_MAX_COUNT _MAX_I64TOSTR_BASE10_COUNT
#define STR10TOINT_TEST_FUNCNAME  atoll
#define STR10TOINT_TEST_TYPE      long long
#define STR10TOINT_TEST_TYPE_MIN  LLONG_MIN
#define STR10TOINT_TEST_TYPE_MAX  LLONG_MAX
#define STR10TOINT_TEST_CHARTYPE  char
#define STR10TOINT_TEST_STRTOINT  strtoll
#define STR10TOINT_TEST_INTTOSTR  _i64toa
#include "t_str10toint-common.c"
