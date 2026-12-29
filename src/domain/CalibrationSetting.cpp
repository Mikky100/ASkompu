#include "CalibrationSetting.h"

#include "CalibrationConfig.h"

namespace domain {
namespace calibration {

bool isValid(uint32_t millimetersPerPulse) {
  return millimetersPerPulse >= CalibrationConfig::MIN_MILLIMETERS_PER_PULSE &&
         millimetersPerPulse <= CalibrationConfig::MAX_MILLIMETERS_PER_PULSE;
}

uint32_t validatedOrDefault(uint32_t millimetersPerPulse) {
  return isValid(millimetersPerPulse)
             ? millimetersPerPulse
             : CalibrationConfig::DEFAULT_MILLIMETERS_PER_PULSE;
}

uint32_t increment(uint32_t millimetersPerPulse) {
  if (millimetersPerPulse >= CalibrationConfig::MAX_MILLIMETERS_PER_PULSE -
                                  CalibrationConfig::MILLIMETERS_PER_PULSE_STEP) {
    return CalibrationConfig::MAX_MILLIMETERS_PER_PULSE;
  }
  return millimetersPerPulse +
         CalibrationConfig::MILLIMETERS_PER_PULSE_STEP;
}

uint32_t decrement(uint32_t millimetersPerPulse) {
  if (millimetersPerPulse <= CalibrationConfig::MIN_MILLIMETERS_PER_PULSE +
                                  CalibrationConfig::MILLIMETERS_PER_PULSE_STEP) {
    return CalibrationConfig::MIN_MILLIMETERS_PER_PULSE;
  }
  return millimetersPerPulse -
         CalibrationConfig::MILLIMETERS_PER_PULSE_STEP;
}

Profiles::Profiles(uint32_t legacy)
    : factors{validatedOrDefault(legacy),
              CalibrationConfig::DEFAULT_MILLIMETERS_PER_PULSE,
              CalibrationConfig::DEFAULT_MILLIMETERS_PER_PULSE} {}

bool Profiles::valid() const {
  if (static_cast<uint8_t>(active) >= TIRE_COUNT) return false;
  for (auto value : factors)
    if (!isValid(value)) return false;
  return true;
}

bool loadLegacy(uint16_t schema, uint32_t value, Profiles& profiles) {
  if (schema < 1 || schema > CalibrationConfig::SETTINGS_SCHEMA_VERSION ||
      !isValid(value))
    return false;
  profiles = Profiles(value);
  return true;
}

ProfileRecord encode(const Profiles& profiles) {
  return {{static_cast<uint32_t>(profiles.active), profiles.factors[0],
           profiles.factors[1], profiles.factors[2]}};
}

bool decode(const ProfileRecord& record, Profiles& profiles) {
  if (record[0] >= TIRE_COUNT) return false;
  Profiles candidate;
  candidate.active = static_cast<Tire>(record[0]);
  for (uint8_t i = 0; i < TIRE_COUNT; ++i)
    candidate.factors[i] = record[i + 1];
  if (!candidate.valid()) return false;
  profiles = candidate;
  return true;
}

}  // namespace calibration
}  // namespace domain
