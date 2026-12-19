/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_TEST_MAX_COUNT _MAX_ITOSTR_BASE10_COUNT
#define STR10TOINT_TEST_FUNCNAME  atoi
#define STR10TOINT_TEST_TYPE      int
#define STR10TOINT_TEST_TYPE_MIN  INT_MIN
#define STR10TOINT_TEST_TYPE_MAX  INT_MAX
#define STR10TOINT_TEST_CHARTYPE  char
#define STR10TOINT_TEST_STRTOINT  strtol
#define STR10TOINT_TEST_INTTOSTR  _itoa
#include "t_str10toint-common.c"
