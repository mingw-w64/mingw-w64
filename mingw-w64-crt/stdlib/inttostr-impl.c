/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <limits.h>
#include <stdlib.h>

/**
 * File Summary:
 *
 * This file contains common implementation for the following functions:
 *
 * - _itow
 * - _ltow
 * - _ultow
 * - _i64toa
 * - _ui64toa
 * - _i64tow
 * - _ui64tow
 *
 * Functions `_itow`, `_ltow` and `_ultow` are missing in:
 *
 * - crtdll.dll on Windows NT 3.1/3.5 and Win9x
 * - msvcrt10.dll
 *
 * Additionally, pre-msvcr71 `_itow` crashes when its `radix` argument is 2.
 *
 * The 64-bit variants are missing in:
 *
 * - crtdll.dll
 * - msvcrt10.dll
 * - msvcrt20.dll
 * - msvcrt40.dll
 *
 * In old versions of i386 msvcrt.dll, functions `_i64toa` and `_i64tow`
 * produce incorrect results for negative input values.
 *
 * Before including this file, the following macros must be defined:
 *
 * - INTTOSTR_IMPL_FUNCNAME: function to define, e.g. `_itow`
 * - INTTOSTR_IMPL_TYPE: integer type to operate on, e.g. `int`
 * - INTTOSTR_IMPL_TYPE_MAX: maximum value of the type, e.g. `INT_MAX`
 *
 * Additionally, the following macros can be defined:
 *
 * - INTTOSTR_IMPL_SIGNED: must be defined when `INTTOSTR_IMPL_TYPE` is signed
 * - INTTOSTR_IMPL_WIDE: must be defined when implementing wide variants
 */

#ifndef INTTOSTR_IMPL_FUNCNAME
#error INTTOSTR_IMPL_FUNCNAME must be defined before including inttostr-impl.c
#endif

#ifndef INTTOSTR_IMPL_TYPE
#error INTTOSTR_IMPL_TYPE must be defined before including inttostr-impl.c
#endif

#ifndef INTTOSTR_IMPL_TYPE_MAX
#error INTTOSTR_IMPL_TYPE_MAX must be defined before including inttostr-impl.c
#endif

#ifdef INTTOSTR_IMPL_SIGNED
#define INTTOSTR_IMPL_UNSIGNED unsigned
#else
#define INTTOSTR_IMPL_UNSIGNED
#endif

#ifdef INTTOSTR_IMPL_WIDE
#define INTTOSTR_IMPL_CHARTYPE wchar_t
#define INTTOSTR_IMPL_CHAR(c)  L ## c
#else
#define INTTOSTR_IMPL_CHARTYPE char
#define INTTOSTR_IMPL_CHAR(c)  c
#endif

static INTTOSTR_IMPL_CHARTYPE digits[36] = {
  INTTOSTR_IMPL_CHAR ('0'),
  INTTOSTR_IMPL_CHAR ('1'),
  INTTOSTR_IMPL_CHAR ('2'),
  INTTOSTR_IMPL_CHAR ('3'),
  INTTOSTR_IMPL_CHAR ('4'),
  INTTOSTR_IMPL_CHAR ('5'),
  INTTOSTR_IMPL_CHAR ('6'),
  INTTOSTR_IMPL_CHAR ('7'),
  INTTOSTR_IMPL_CHAR ('8'),
  INTTOSTR_IMPL_CHAR ('9'),
  INTTOSTR_IMPL_CHAR ('a'),
  INTTOSTR_IMPL_CHAR ('b'),
  INTTOSTR_IMPL_CHAR ('c'),
  INTTOSTR_IMPL_CHAR ('d'),
  INTTOSTR_IMPL_CHAR ('e'),
  INTTOSTR_IMPL_CHAR ('f'),
  INTTOSTR_IMPL_CHAR ('g'),
  INTTOSTR_IMPL_CHAR ('h'),
  INTTOSTR_IMPL_CHAR ('i'),
  INTTOSTR_IMPL_CHAR ('j'),
  INTTOSTR_IMPL_CHAR ('k'),
  INTTOSTR_IMPL_CHAR ('l'),
  INTTOSTR_IMPL_CHAR ('m'),
  INTTOSTR_IMPL_CHAR ('n'),
  INTTOSTR_IMPL_CHAR ('o'),
  INTTOSTR_IMPL_CHAR ('p'),
  INTTOSTR_IMPL_CHAR ('q'),
  INTTOSTR_IMPL_CHAR ('r'),
  INTTOSTR_IMPL_CHAR ('s'),
  INTTOSTR_IMPL_CHAR ('t'),
  INTTOSTR_IMPL_CHAR ('u'),
  INTTOSTR_IMPL_CHAR ('v'),
  INTTOSTR_IMPL_CHAR ('w'),
  INTTOSTR_IMPL_CHAR ('x'),
  INTTOSTR_IMPL_CHAR ('y'),
  INTTOSTR_IMPL_CHAR ('z'),
};

static void unsigned_to_string (INTTOSTR_IMPL_UNSIGNED INTTOSTR_IMPL_TYPE value, INTTOSTR_IMPL_CHARTYPE *dest, unsigned radix) {
  size_t i = 0;

  do {
    dest[i++] = digits[value % radix];
  } while (value /= radix);

  /**
   * Reverse order of digits written to `dest`;
   * so far, they were written in reversed order.
   */
  for (size_t j = 0; j < i / 2; ++j) {
    INTTOSTR_IMPL_CHARTYPE digit = dest[i - j - 1];
    dest[i - j - 1] = dest[j];
    dest[j] = digit;
  }

  dest[i] = INTTOSTR_IMPL_CHAR ('\0');
}

#ifdef INTTOSTR_IMPL_SIGNED
static void signed_to_string (INTTOSTR_IMPL_TYPE value, INTTOSTR_IMPL_CHARTYPE *dest, unsigned radix) {
  const INTTOSTR_IMPL_UNSIGNED INTTOSTR_IMPL_TYPE signed_value_max = INTTOSTR_IMPL_TYPE_MAX;
  /**
   * For any `radix` other than 10, `value` is always interpreted as an
   * unsigned value regardless of its real type.
   */
  INTTOSTR_IMPL_UNSIGNED INTTOSTR_IMPL_TYPE unsigned_value = (INTTOSTR_IMPL_UNSIGNED INTTOSTR_IMPL_TYPE) value;

  /**
   * The minus sign is only written to `dest` when `radix` is 10.
   */
  if (radix == 10 && value < 0) {
    dest[0] = INTTOSTR_IMPL_CHAR ('-');
    dest   += 1;
    /**
     * This statement is equivalent to `abs (value)`; use of unsigned
     * arithmetic allows to avoid signed overflow for the minimal value of
     * `INTTOSTR_IMPL_TYPE`.
     */
    unsigned_value = signed_value_max - (unsigned_value & signed_value_max) + 1U;
  }

  unsigned_to_string (unsigned_value, dest, radix);
}
#endif

INTTOSTR_IMPL_CHARTYPE *__cdecl INTTOSTR_IMPL_FUNCNAME (INTTOSTR_IMPL_TYPE value, INTTOSTR_IMPL_CHARTYPE *dest, int radix) {
  /**
   * Valid values for `radix` are [2,36].
   *
   * NOTE: CRT versions appear to proceed even with invalid `radix` value;
   *   produced strings appear to contain code point outside of ASCII range.
   */
  if (!(radix >= 2 && radix <= 36)) {
    radix = 10;
  }

#ifdef INTTOSTR_IMPL_SIGNED
  signed_to_string (value, dest, (unsigned) radix);
#else
  unsigned_to_string (value, dest, (unsigned) radix);
#endif

  return dest;
}

INTTOSTR_IMPL_CHARTYPE *(__cdecl *__MINGW_IMP_SYMBOL (INTTOSTR_IMPL_FUNCNAME)) (INTTOSTR_IMPL_TYPE, INTTOSTR_IMPL_CHARTYPE *, int) = INTTOSTR_IMPL_FUNCNAME;
