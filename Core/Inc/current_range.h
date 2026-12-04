#ifndef CURRENT_RANGE_H
#define CURRENT_RANGE_H

#include <stdint.h>

/*
 * Two output ranges: full current up to the range voltage, a lower current
 * above it. The buck-boost GaNs reached 110 C at 30 V / 5 A without airflow.
 *
 * V is the larger of the voltage target and the ramped voltage, so the low
 * range already holds while the output slews down from a high setpoint.
 */
static inline uint32_t CurrentRange_CapMa(uint32_t voltage_target_mv,
                                          uint32_t voltage_applied_mv,
                                          uint32_t range_voltage_mv,
                                          uint32_t current_max_ma,
                                          uint32_t current_high_v_max_ma)
{
  uint32_t voltage_mv = (voltage_target_mv > voltage_applied_mv)
                        ? voltage_target_mv : voltage_applied_mv;

  return (voltage_mv > range_voltage_mv) ? current_high_v_max_ma : current_max_ma;
}

#endif /* CURRENT_RANGE_H */
