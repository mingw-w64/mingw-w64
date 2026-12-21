#include <math.h>

#include "libtest.h"

/* Taking the address forces an out-of-line definition with C++ inline
   semantics.  Keep the call indirect even when optimizing.  */
static bool check (float (__cdecl *fn) (float), float expected)
{
  float (__cdecl *volatile call) (float) = fn;
  float result = call (1.0f);
  return fabsf (result - expected) < 1e-5f;
}

static bool check (float (__cdecl *fn) (float, float), float expected)
{
  float (__cdecl *volatile call) (float, float) = fn;
  float result = call (3.0f, 4.0f);
  return fabsf (result - expected) < 1e-5f;
}

static bool check_frexp_ldexp ()
{
  float (__cdecl *volatile split) (float, int *) = frexpf;
  float (__cdecl *volatile scale) (float, int) = ldexpf;
  int exponent = 0;
  float fraction = split (12.0f, &exponent);

  return fraction == 0.75f && exponent == 4
         && scale (fraction, exponent) == 12.0f;
}

int main ()
{
  mingw_test_init ();

  return !(check (expf, 2.718282f)
           && check (sinhf, 1.175201f)
           && check (coshf, 1.543081f)
           && check (tanhf, 0.761594f)
           && check (hypotf, 5.0f)
           && check (powf, 81.0f)
           && check_frexp_ldexp ());
}
