/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_TEST_MAX_COUNT _MAX_LTOSTR_BASE10_COUNT
#define STR10TOINT_TEST_FUNCNAME  _wtol
#define STR10TOINT_TEST_TYPE      long
#define STR10TOINT_TEST_TYPE_MIN  LONG_MIN
#define STR10TOINT_TEST_TYPE_MAX  LONG_MAX
#define STR10TOINT_TEST_CHARTYPE  wchar_t
#define STR10TOINT_TEST_STRTOINT  wcstol
#define STR10TOINT_TEST_INTTOSTR  _ltow
#include "t_str10toint-common.c"
