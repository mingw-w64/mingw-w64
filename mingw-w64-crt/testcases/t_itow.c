/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define INTTOSTR_TEST_MAX_COUNT _MAX_ITOSTR_BASE2_COUNT
#define INTTOSTR_TEST_TYPE      int
#define INTTOSTR_TEST_TYPE_MIN  INT_MIN
#define INTTOSTR_TEST_TYPE_MAX  INT_MAX
#define INTTOSTR_TEST_CHARTYPE  wchar_t
#define INTTOSTR_TEST_FUNC      _itow
#define INTTOSTR_TEST_STRTOINT  wcstol
#include "t_inttostr-common.c"
