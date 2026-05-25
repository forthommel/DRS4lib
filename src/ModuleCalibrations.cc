#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "DRS4lib/ModuleCalibrations.h"

using namespace drs4;

ModuleCalibrations::ModuleCalibrations(size_t num_groups,
                                       size_t num_channels,
                                       const std::string& path,
                                       bool new_format) {
  for (size_t i = 0; i < num_groups; ++i)
    addGroupCalibrations(num_channels, path + "gr" + std::to_string(i), new_format);
}

void ModuleCalibrations::loadCaenBinaryModuleCalibrations(const std::string& path, size_t sampling_frequency_id) {
  static constexpr size_t num_sampling_frequencies = 4;
  std::ifstream input_file(path, std::ios::in | std::ios::binary);
  for (size_t ifreq = 0; ifreq < num_sampling_frequencies; ++ifreq)
    for (size_t igrp = 0; igrp < 4; ++igrp) {
      GroupCalibrationStruct group_corrections_table;
      input_file.read(reinterpret_cast<char*>(&group_corrections_table), sizeof(GroupCalibrationStruct));
      if (sampling_frequency_id != ifreq)
        continue;
      groups_calibrations_.emplace_back(GroupCalibrationStruct::kMaxNumChannels, group_corrections_table);
    }
}

void ModuleCalibrations::addGroupCalibrations(size_t num_channels, const std::string& path, bool new_format) {
  groups_calibrations_.emplace_back(num_channels, path, new_format);
}

const GroupCalibrations& ModuleCalibrations::groupCalibrations(size_t igroup) const {
  if (igroup >= groups_calibrations_.size())
    throw std::runtime_error("Failed to retrieve calibration for group '" + std::to_string(igroup) + "'.");
  return groups_calibrations_.at(igroup);
}

namespace drs4 {
  std::ostream& operator<<(std::ostream& os, const ModuleCalibrations& calib) {
    os << "ModuleCalibrations{Groups=[";
    std::string sep;
    for (const auto& grp_calib : calib.groups_calibrations_)
      os << sep << grp_calib, sep = ", ";
    return os << "]}";
  }
}  // namespace drs4
