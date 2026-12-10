/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define INTTOSTR_TEST_MAX_COUNT _MAX_I64TOSTR_BASE2_COUNT
#define INTTOSTR_TEST_TYPE      __int64
#define INTTOSTR_TEST_TYPE_MIN  _I64_MIN
#define INTTOSTR_TEST_TYPE_MAX  _I64_MAX
#define INTTOSTR_TEST_CHARTYPE  wchar_t
#define INTTOSTR_TEST_FUNC      _i64tow
#define INTTOSTR_TEST_STRTOINT  _wcstoi64
#include "t_inttostr-common.c"
