#pragma once

#include <array>
#include <cstdint>

namespace domain {
namespace calibration {

bool isValid(uint32_t millimetersPerPulse);
uint32_t validatedOrDefault(uint32_t millimetersPerPulse);
uint32_t increment(uint32_t millimetersPerPulse);
uint32_t decrement(uint32_t millimetersPerPulse);

enum class Tire : uint8_t { SORA, TALVI, ASFALTTI };
constexpr uint8_t TIRE_COUNT = 3;

struct Profiles {
  explicit Profiles(uint32_t legacy = 0);
  Tire active = Tire::SORA;
  uint32_t factors[TIRE_COUNT];

  uint32_t current() const { return factors[static_cast<uint8_t>(active)]; }
  void setCurrent(uint32_t value) { factors[static_cast<uint8_t>(active)] = value; }
  bool valid() const;
};

// One NVS blob under a versioned key. No compiler-dependent struct padding.
using ProfileRecord = std::array<uint32_t, 1 + TIRE_COUNT>;
bool loadLegacy(uint16_t schema, uint32_t value, Profiles& profiles);
ProfileRecord encode(const Profiles& profiles);
bool decode(const ProfileRecord& record, Profiles& profiles);

}  // namespace calibration
}  // namespace domain
