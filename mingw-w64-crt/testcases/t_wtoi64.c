/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_TEST_MAX_COUNT _MAX_I64TOSTR_BASE10_COUNT
#define STR10TOINT_TEST_FUNCNAME  _wtoi64
#define STR10TOINT_TEST_TYPE      __int64
#define STR10TOINT_TEST_TYPE_MIN  _I64_MIN
#define STR10TOINT_TEST_TYPE_MAX  _I64_MAX
#define STR10TOINT_TEST_CHARTYPE  wchar_t
#define STR10TOINT_TEST_STRTOINT  _wcstoi64
#define STR10TOINT_TEST_INTTOSTR  _i64tow
#include "t_str10toint-common.c"
