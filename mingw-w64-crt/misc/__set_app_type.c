/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include "internal.h"

void __cdecl __set_app_type (int type) {
  (void)type;
}

void (__cdecl *__MINGW_IMP_SYMBOL(__set_app_type))(int) = __set_app_type;

void __attribute__((alias("__set_app_type"))) __cdecl _set_app_type(int);
extern void __attribute__((alias(__MINGW64_STRINGIFY(__MINGW_IMP_SYMBOL(__set_app_type))))) (__cdecl *__MINGW_IMP_SYMBOL(_set_app_type))(int);
