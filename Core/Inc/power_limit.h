#ifndef POWER_LIMIT_H
#define POWER_LIMIT_H

#include <stdint.h>

/*
 * Output power limit applied through the analog CC loop.
 *
 * The buck-boost GaNs run hottest at high output voltage and full current,
 * so the CC setpoint is capped at P_max / V. Below P_max / I_max (27 V at
 * 135 W and 5 A) the cap sits above the 5 A range and changes nothing.
 *
 * V is the larger of the voltage target and the ramped voltage, so the cap
 * already holds while the output slews down from a high setpoint. In CC
 * the output falls below Vset, so real power stays below the cap.
 */
static inline uint32_t PowerLimit_CurrentCapMa(uint32_t voltage_target_mv,
                                               uint32_t voltage_applied_mv,
                                               uint32_t power_max_mw,
                                               uint32_t current_max_ma)
{
  uint32_t voltage_mv = (voltage_target_mv > voltage_applied_mv)
                        ? voltage_target_mv : voltage_applied_mv;
  uint64_t cap_ma;

  if (voltage_mv == 0U)
  {
    return current_max_ma;
  }
  cap_ma = ((uint64_t)power_max_mw * 1000U) / voltage_mv;
  return (cap_ma < current_max_ma) ? (uint32_t)cap_ma : current_max_ma;
}

#endif /* POWER_LIMIT_H */
