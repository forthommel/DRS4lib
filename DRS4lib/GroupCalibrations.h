#ifndef DRS4lib_GroupCalibrations_h
#define DRS4lib_GroupCalibrations_h

#include <string>
#include <vector>

#include "DRS4lib/ChannelCalibrations.h"

namespace drs4 {
  struct GroupCalibrationStruct {
    static constexpr size_t kMaxNumChannels = 9, kMaxNumSamples = 1024;
    int16_t cell[kMaxNumChannels][kMaxNumSamples];
    int8_t nsample[kMaxNumChannels][kMaxNumSamples];
    float time[kMaxNumSamples];
  };

  class GroupCalibrations {
  public:
    explicit GroupCalibrations(size_t num_channels, const std::string& path, bool legacy_format);
    explicit GroupCalibrations(size_t num_channels, const GroupCalibrationStruct&);

    void loadVoltageCalibrations(const std::string& postfix = "_cell.txt");
    void loadSampleCalibrations(const std::string& postfix = "_nsample.txt");
    void loadTimeCalibrations(const std::string& postfix = "_time.txt");

    friend std::ostream& operator<<(std::ostream&, const GroupCalibrations&);

    float timeCalibration(size_t) const;
    const ChannelCalibrations& channelCalibrations(size_t) const;

  private:
    const std::string base_path_;
    const bool legacy_format_;

    std::vector<ChannelCalibrations> channels_calibrations_;
    std::vector<float> tcal_dV_;
    std::vector<float> tcal_;
    float dV_sum_{0.};
  };
}  // namespace drs4

#endif
