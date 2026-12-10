/**
 * This file has no copyright assigned and is placed in the Public Domain.
 * This file is part of the mingw-w64 runtime package.
 * No warranty is given; refer to the file DISCLAIMER.PD within this package.
 */

#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <wchar.h>

/* mingw-w64 headers */
#include "libtest.h"

/**
 * Test Summary:
 *
 * This is a generic test for the following functions:
 *
 * - _ito{a,w}
 * - _lto{a,w}
 * - _ulto{a,w}
 * - _i64to{a,w}
 * - _ui64to{a,w}
 */

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Wtype-limits"
#endif

int main (void) {
  mingw_test_init ();

  INTTOSTR_TEST_CHARTYPE out[INTTOSTR_TEST_MAX_COUNT];
  INTTOSTR_TEST_TYPE in    = INTTOSTR_TEST_TYPE_MIN;
  INTTOSTR_TEST_TYPE steps = 1000;
  INTTOSTR_TEST_TYPE step  = INTTOSTR_TEST_TYPE_MAX / steps;

  if ((~(INTTOSTR_TEST_TYPE) 0) < 0) {
    step *= 2;
  }

  /**
   * Since these functions only write minus sign when `radix` is 10,
   * we use 10 for any negative value so that converting string back to
   * number will produce the same negative value.
   */
  int radix = 10;

  for (INTTOSTR_TEST_TYPE i = 0; i <= steps; ++i) {
    if (i == steps) {
      in    = INTTOSTR_TEST_TYPE_MAX;
      radix = 10;
    }

    /**
     * Convert `in` to string.
     */
    INTTOSTR_TEST_FUNC (in, out, radix);

    /**
     * Convert string back to number.
     */
    INTTOSTR_TEST_CHARTYPE *ptr   = NULL;
    INTTOSTR_TEST_TYPE      value = INTTOSTR_TEST_STRTOINT (out, &ptr, radix);

    assert (ptr != NULL && *ptr == 0);
    /**
     * Only check results of string-to-number conversion for positive values
     * or when `radix` is 10.
     */
    if (in >= 0 || radix == 10) {
      assert (value == in);
    }

    radix += 1;

    if (radix > 36) {
      radix = 2;
    }

    /* `in` is already the maximum in the last iteration; adding `step` would overflow. */
    if (i != steps) {
      in += step;
    }
  }

  return 0;
}
