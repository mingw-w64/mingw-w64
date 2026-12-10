/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#define INTTOSTR_IMPL_FUNCNAME _itow
#define INTTOSTR_IMPL_TYPE     int
#define INTTOSTR_IMPL_TYPE_MAX INT_MAX
#define INTTOSTR_IMPL_SIGNED
#define INTTOSTR_IMPL_WIDE
#include "inttostr-impl.c"
