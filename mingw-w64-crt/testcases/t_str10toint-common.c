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
 * - atoi
 * - atol
 * - atoll
 * - _atoi64
 * - _wtoi
 * - _wtol
 * - _wtoll
 * - _wtoi64
 *
 * This test verifies that ato* functions such as `atol` produce the same
 * results as strto* functions such as `strtol` for valid input.
 */

int main (void) {
  mingw_test_init ();

  STR10TOINT_TEST_CHARTYPE str[STR10TOINT_TEST_MAX_COUNT];
  STR10TOINT_TEST_TYPE in    = STR10TOINT_TEST_TYPE_MIN;
  STR10TOINT_TEST_TYPE steps = 1000;
  STR10TOINT_TEST_TYPE step  = STR10TOINT_TEST_TYPE_MAX / steps;

  if ((~(STR10TOINT_TEST_TYPE) 0) < 0) {
    step *= 2;
  }

  for (STR10TOINT_TEST_TYPE i = 0; i <= steps; ++i) {
    if (i == steps) {
      in = STR10TOINT_TEST_TYPE_MAX;
    }

    STR10TOINT_TEST_INTTOSTR (in, str, 10);
    STR10TOINT_TEST_CHARTYPE *ptr = NULL;

    STR10TOINT_TEST_TYPE value1 = STR10TOINT_TEST_FUNCNAME (str);
    STR10TOINT_TEST_TYPE value2 = STR10TOINT_TEST_STRTOINT (str, &ptr, 10);

    assert (ptr != NULL && *ptr == 0);
    assert (value1 == value2);

    /**
     * `in` is already the maximum in the last iteration;
     * adding `step` would overflow.
     */
    if (i != steps) {
      in += step;
    }
  }

  return 0;
}
