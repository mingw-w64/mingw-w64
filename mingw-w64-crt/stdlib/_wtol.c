/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define STR10TOINT_IMPL_FUNCNAME _wtol
#define STR10TOINT_IMPL_TYPE     long
#define STR10TOINT_IMPL_CHARTYPE wchar_t
#define STR10TOINT_IMPL_STRTOINT wcstol
#include "str10toint-impl.c"
