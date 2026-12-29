#pragma once

#include <cstdint>

#include "domain/CalibrationSetting.h"
#include "domain/DisplaySetting.h"
#include "domain/CompetitionRecords.h"

namespace settings {

struct CalibrationLoadResult {
  domain::calibration::Profiles profiles;
  bool usedDefault;
};

struct TextColorLoadResult {
  domain::TextColor color;
  bool usedDefault;
};

struct CompetitionSettingsLoadResult {
  domain::CompetitionSettings settings;
  bool usedDefault;
};

struct DebugDisplaySettingsLoadResult {
  domain::DebugDisplaySettings settings;
  bool usedDefault;
};

struct DisplaySettingsLoadResult {
  domain::DisplaySettings settings;
  bool usedDefault;
};

class SettingsRepository {
 public:
  CalibrationLoadResult loadCalibration() const;
  bool saveCalibration(const domain::calibration::Profiles& profiles) const;
  TextColorLoadResult loadTextColor() const;
  bool saveTextColor(domain::TextColor color) const;
  CompetitionSettingsLoadResult loadCompetitionSettings() const;
  bool saveCompetitionSettings(
      const domain::CompetitionSettings& settings) const;
  DebugDisplaySettingsLoadResult loadDebugDisplaySettings() const;
  bool saveDebugDisplaySettings(
      const domain::DebugDisplaySettings& settings) const;
  DisplaySettingsLoadResult loadDisplaySettings() const;
  bool saveDisplaySettings(const domain::DisplaySettings& settings) const;
};

}  // namespace settings
