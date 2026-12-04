#include "power_limit.h"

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
  const uint32_t pmax = 135000U;
  const uint32_t imax = 5000U;

  ExpectEq(PowerLimit_CurrentCapMa(0U, 0U, pmax, imax), imax, "0 V keeps 5 A");
  ExpectEq(PowerLimit_CurrentCapMa(12000U, 12000U, pmax, imax), imax, "12 V keeps 5 A");
  ExpectEq(PowerLimit_CurrentCapMa(27000U, 27000U, pmax, imax), imax, "27 V is the knee");
  ExpectEq(PowerLimit_CurrentCapMa(28000U, 28000U, pmax, imax), 4821U, "28 V caps at 4.82 A");
  ExpectEq(PowerLimit_CurrentCapMa(30000U, 30000U, pmax, imax), 4500U, "30 V caps at 4.5 A");
  ExpectEq(PowerLimit_CurrentCapMa(30000U, 5000U, pmax, imax), 4500U, "cap holds while ramping up");
  ExpectEq(PowerLimit_CurrentCapMa(10000U, 30000U, pmax, imax), 4500U, "cap holds while ramping down");

  if (g_failures == 0)
  {
    printf("test_power_limit: all passed\n");
  }
  return g_failures ? 1 : 0;
}
