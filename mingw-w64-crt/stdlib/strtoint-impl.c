/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>

/**
 * File Summary:
 *
 * This file contains common implementation for the following functions:
 *
 * - _strtoi64, strtoll, strtoimax
 * - _strtoui64, strtoull, strtoumax
 * - _wcstoi64, wcstoll, wcstoimax
 * - _wcstoui64, wcstoull, wcstoumax
 *
 * The 64-bit "i64", "ll" and "max" variants are missing in:
 *
 * - crtdll.dll
 * - msvcrt10.dll
 * - msvcrt20.dll
 * - msvcrt40.dll
 * - pre-XP i386 msvcrt.dll
 *
 * The 64-bit "ll" and "max" variants are also missing in:
 *
 * - All versions of msvcrt.dll
 * - msvcr70.dll
 * - msvcr71.dll
 * - msvcr80.dll
 * - msvcr90.dll
 * - msvcr100.dll
 * - msvcr110.dll
 *
 * For CRTs which have "i64" variants, but not "ll" and "max" variants,
 * the "ll" and "max" variants are defined as aliases for "i64" variants.
 *
 * Before including this file, the following macros must be defined:
 *
 * - STRTOINT_IMPL_FUNCNAME: function to define, e.g. `_strtoi64`
 * - STRTOINT_IMPL_TYPE: function's return type, e.g. `__int64`
 * - STRTOINT_IMPL_TYPE_MIN: minimum value of `STRTOINT_IMPL_TYPE`
 * - STRTOINT_IMPL_TYPE_MAX: maximum value of `STRTOINT_IMPL_TYPE`
 *
 * Additionally, the following macros can be defined:
 *
 * STRTOINT_IMPL_SIGNED: must be defined when `STRTOINT_IMPL_TYPE` is signed
 * STRTOINT_IMPL_WIDE: must be defined when implementing wide variants
 *
 * Some 64-bit variants, such as `_strtoi64`, `strtoll` and `strtoimax`,
 * are completely equivalent. In order to avoid redundant code, only "i64"
 * variant is defined and "ll" and "max" variants are provided as aliases
 * for the "i64" variant:
 *
 * STRTOINT_IMPL_ALIAS_LL: name of the "ll" variant, e.g. `strtoll`
 * STRTOINT_IMPL_ALIAS_LL_TYPE: return type of the "ll" variant
 *
 * STRTOINT_IMPL_ALIAS_INTMAX: name of the "max" variant, e.g. `strtoimax`
 * STRTOINT_IMPL_ALIAS_INTMAX_TYPE: return type of the "max" variant
 */

/**
 * Limitations of Narrow Variants.
 *
 * Narrow variants such as `_strtoi64` have significant limitation that they
 * are only capable of operating on ASCII strings; they expect that characters
 * a...z and A...Z are contiguous, which is true for ASCII but not EBCDIC.
 *
 * Additionally, ctype.h function are only capable of operating on single-byte
 * characters, which means that narrow variants may fail to recognize leading
 * whitespace characters in multibyte locales.
 *
 * Since narrow variants are only capable of operating on ASCII strings,
 * use of ctype.h functions shall be avoided as they are locale-dependent;
 * instead, we use simple ASCII-only replacements.
 */

#ifndef STRTOINT_IMPL_FUNCNAME
#error STRTOINT_IMPL_FUNCNAME must be defined before including strtoint-impl.c
#endif

#ifndef STRTOINT_IMPL_TYPE
#error STRTOINT_IMPL_TYPE must be defined before including strtoint-impl.c
#endif

#ifndef STRTOINT_IMPL_TYPE_MIN
#error STRTOINT_IMPL_TYPE_MIN must be defined before including strtoint-impl.c
#endif

#ifndef STRTOINT_IMPL_TYPE_MAX
#error STRTOINT_IMPL_TYPE_MAX must be defined before including strtoint-impl.c
#endif

#ifdef STRTOINT_IMPL_SIGNED
#define STRTOINT_IMPL_UNSIGNED unsigned
#else
#define STRTOINT_IMPL_UNSIGNED
#endif

#ifdef STRTOINT_IMPL_WIDE
#define STRTOINT_IMPL_CHARTYPE wchar_t
#define STRTOINT_IMPL_CHAR(c)  L ## c
#define STRTOINT_IMPL_ISDIGIT  iswdigit
#define STRTOINT_IMPL_ISLOWER  iswlower
#define STRTOINT_IMPL_ISSPACE  iswspace
#define STRTOINT_IMPL_ISUPPER  iswupper
#else
#define STRTOINT_IMPL_CHAR(c)  c
#define STRTOINT_IMPL_CHARTYPE char

static inline int isdigit_ascii (int c) {
  return (c >= '0' && c <= '9');
}

static inline int islower_ascii (int c) {
  return (c >= 'a' && c <= 'z');
}

static inline int isspace_ascii (int c) {
  return (c == ' ' || (c >= 0x09 && c <= 0x0D));
}

static inline int isupper_ascii (int c) {
  return (c >= 'A' && c <= 'Z');
}

#define STRTOINT_IMPL_ISDIGIT(c) isdigit_ascii ((unsigned char) c)
#define STRTOINT_IMPL_ISLOWER(c) islower_ascii ((unsigned char) c)
#define STRTOINT_IMPL_ISSPACE(c) isspace_ascii ((unsigned char) c)
#define STRTOINT_IMPL_ISUPPER(c) isupper_ascii ((unsigned char) c)
#endif

static inline int GetDigit (STRTOINT_IMPL_CHARTYPE c) {
  if (STRTOINT_IMPL_ISDIGIT (c)) {
    return c - STRTOINT_IMPL_CHAR ('0');
  }

  if (STRTOINT_IMPL_ISLOWER (c)) {
    return c - STRTOINT_IMPL_CHAR ('a') + 10;
  }

  if (STRTOINT_IMPL_ISUPPER (c)) {
    return c - STRTOINT_IMPL_CHAR ('A') + 10;
  }

  return -1;
}

STRTOINT_IMPL_TYPE STRTOINT_IMPL_FUNCNAME (
  const STRTOINT_IMPL_CHARTYPE *__restrict__ str,
  STRTOINT_IMPL_CHARTYPE **__restrict__ endptr,
  int base
) {
  /**
   * POSIX, but not ISO C, mandates setting `EINVAL` for invalid `base` values.
   */
  if (base != 0 && !(base >= 2 && base <= 36)) {
    goto einval;
  }

  /**
   * Next character from `str` to process.
   */
  const STRTOINT_IMPL_CHARTYPE *next = str;

  /**
   * Skip initial part of `str` consisting of whitespace.
   */
  while (STRTOINT_IMPL_ISSPACE (next[0])) {
    next += 1;
  }

  /**
   * Set to -1 when subject sequence is preceded by a minus sign.
   */
  int sign = 1;

  if (next[0] == STRTOINT_IMPL_CHAR ('-')) {
    sign  = -1;
    next += 1;
  } else if (next[0] == STRTOINT_IMPL_CHAR ('+')) {
    next += 1;
  }

  if (base == 0) {
    if (next[0] == STRTOINT_IMPL_CHAR ('0')) {
      if (next[1] == STRTOINT_IMPL_CHAR ('x') || next[1] == STRTOINT_IMPL_CHAR ('X')) {
        base = 16;
      } else {
        base = 8;
      }
    } else {
      base = 10;
    }
  }

  /**
   * Check for optional `0x` and `0X` prefix.
   */
  if (base == 16 && next[0] == STRTOINT_IMPL_CHAR ('0')) {
    if (next[1] == STRTOINT_IMPL_CHAR ('x') || next[1] == STRTOINT_IMPL_CHAR ('X')) {
      next += 2;
    }
  }

  /**
   * If `str` does not contain valid subject sequence, no conversion can be
   * performed; if `endptr` is non-NULL, we must store `str` as-is in there.
   */
  int digit = GetDigit (next[0]);

  /**
   * POSIX, but not ISO C, mandates setting `EINVAL` when no conversion
   * has occurred.
   */
  if (!(digit >= 0 && digit < base)) {
    goto einval;
  }

  /**
   * This is the unsigned value accumulated from converting `str`.
   */
  STRTOINT_IMPL_UNSIGNED STRTOINT_IMPL_TYPE value = 0;
  /**
   * This is set to `1` if overflow has occurred; when `endptr` is non-NULL,
   * we must continue processing until we reach the end of subject sequence.
   */
  int overflow = 0;

  do {
    /**
     * Get next digit from `str`.
     */
    digit = GetDigit (next[0]);

    if (!(digit >= 0 && digit < base)) {
      if (endptr != NULL) {
        *endptr = (STRTOINT_IMPL_CHARTYPE *) next;
      }

      break;
    }

    if (!overflow && __builtin_mul_overflow (value, base, &value)) {
      overflow = 1;

      if (endptr == NULL) {
        break;
      }
    }

    if (!overflow && __builtin_add_overflow (value, digit, &value)) {
      overflow = 1;

      if (endptr == NULL) {
        break;
      }
    }

    next += 1;
  } while (1);

#ifdef STRTOINT_IMPL_SIGNED
  if (!overflow) {
    if (sign > 0 && value > STRTOINT_IMPL_TYPE_MAX) {
      overflow = 1;
    }

    if (sign < 0 && value > (STRTOINT_IMPL_UNSIGNED STRTOINT_IMPL_TYPE) STRTOINT_IMPL_TYPE_MAX + 1U) {
      overflow = 1;
    }
  }

  if (overflow) {
    errno = ERANGE;
    return sign > 0 ? STRTOINT_IMPL_TYPE_MAX : STRTOINT_IMPL_TYPE_MIN;
  }
#else
  if (overflow) {
    errno = ERANGE;
    return STRTOINT_IMPL_TYPE_MAX;
  }
#endif

  return (STRTOINT_IMPL_TYPE) (sign * value);

einval:
  errno = EINVAL;

  if (endptr != NULL) {
    *endptr = (STRTOINT_IMPL_CHARTYPE *) str;
  }

  return 0;
}

/**
 * Provide import symbol.
 */
STRTOINT_IMPL_TYPE (__cdecl *__MINGW_IMP_SYMBOL (STRTOINT_IMPL_FUNCNAME)) (const STRTOINT_IMPL_CHARTYPE *, STRTOINT_IMPL_CHARTYPE **, int) = STRTOINT_IMPL_FUNCNAME;

/**
 * Define `[unsigned] long long` variant as an alias.
 */
#ifdef STRTOINT_IMPL_ALIAS_LL
#ifndef STRTOINT_IMPL_ALIAS_LL_TYPE
#error STRTOINT_IMPL_ALIAS_LL_TYPE must be defined when STRTOINT_IMPL_ALIAS_LL is defined
#endif

/**
 * Alias for plain symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (STRTOINT_IMPL_FUNCNAME))))
STRTOINT_IMPL_ALIAS_LL_TYPE __cdecl STRTOINT_IMPL_ALIAS_LL (const STRTOINT_IMPL_CHARTYPE *__restrict__, STRTOINT_IMPL_CHARTYPE **__restrict__, int);

/**
 * Alias for import symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (__MINGW_IMP_SYMBOL (STRTOINT_IMPL_FUNCNAME)))))
extern STRTOINT_IMPL_ALIAS_LL_TYPE (__cdecl *__MINGW_IMP_SYMBOL (STRTOINT_IMPL_ALIAS_LL)) (const STRTOINT_IMPL_CHARTYPE *__restrict__, STRTOINT_IMPL_CHARTYPE **__restrict__, int);
#endif

/**
 * Define `[u]intmax_t` variant as an alias.
 */
#ifdef STRTOINT_IMPL_ALIAS_INTMAX
#ifndef STRTOINT_IMPL_ALIAS_INTMAX_TYPE
#error STRTOINT_IMPL_ALIAS_INTMAX_TYPE must be defined when STRTOINT_IMPL_ALIAS_INTMAX is defined
#endif

/**
 * Alias for plain symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (STRTOINT_IMPL_FUNCNAME))))
STRTOINT_IMPL_ALIAS_INTMAX_TYPE __cdecl STRTOINT_IMPL_ALIAS_INTMAX (const STRTOINT_IMPL_CHARTYPE *__restrict__, STRTOINT_IMPL_CHARTYPE **__restrict__, int);

/**
 * Alias for import symbol.
 */
__attribute__ ((alias (__MINGW64_STRINGIFY (__MINGW_IMP_SYMBOL (STRTOINT_IMPL_FUNCNAME)))))
extern STRTOINT_IMPL_ALIAS_INTMAX_TYPE (__cdecl *__MINGW_IMP_SYMBOL (STRTOINT_IMPL_ALIAS_INTMAX)) (const STRTOINT_IMPL_CHARTYPE *__restrict__, STRTOINT_IMPL_CHARTYPE **__restrict__, int);
#endif
