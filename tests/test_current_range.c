#include "current_range.h"

#include <stdio.h>
#include <stdint.h>

static int g_failures;

static void ExpectEq(uint32_t got, uint32_t want, const char *msg)
{
  if (got != want)
  {
    g_failures++;
    printf("FAIL: %s (got %lu want %lu)\n", msg,
           (unsigned long)got, (unsigned long)want);
  }
}

int main(void)
{
  const uint32_t knee = 25000U;
  const uint32_t imax = 5000U;
  const uint32_t ihigh = 4000U;

  ExpectEq(CurrentRange_CapMa(0U, 0U, knee, imax, ihigh), imax, "0 V keeps 5 A");
  ExpectEq(CurrentRange_CapMa(25000U, 25000U, knee, imax, ihigh), imax, "25.000 V keeps 5 A");
  ExpectEq(CurrentRange_CapMa(25001U, 25001U, knee, imax, ihigh), ihigh, "above 25 V caps at 4 A");
  ExpectEq(CurrentRange_CapMa(30000U, 30000U, knee, imax, ihigh), ihigh, "30 V caps at 4 A");
  ExpectEq(CurrentRange_CapMa(30000U, 5000U, knee, imax, ihigh), ihigh, "cap holds while ramping up");
  ExpectEq(CurrentRange_CapMa(10000U, 30000U, knee, imax, ihigh), ihigh, "cap holds while ramping down");

  if (g_failures == 0)
  {
    printf("test_current_range: PASS\n");
  }
  return g_failures ? 1 : 0;
}
