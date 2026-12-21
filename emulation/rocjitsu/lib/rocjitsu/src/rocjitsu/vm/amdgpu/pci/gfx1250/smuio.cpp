// Copyright (c) 2026 Advanced Micro Devices, Inc.
// SPDX-License-Identifier: MIT

#include "rocjitsu/vm/amdgpu/pci/gfx1250/smuio.h"
#include "rocjitsu/vm/amdgpu/pci/gfx1250/profile.h"

#include "rocjitsu/vm/amdgpu/hsa_clock.h"

namespace rocjitsu {
namespace {

// Offsets from the driver's smuio_15_0_8_offset.h. smuio_v15_0_8_get_gpu_clock_counter()
// reads UPPER, LOWER and UPPER again, and LOWER once more if UPPER moved.
constexpr uint32_t kSegment = 1;
constexpr uint32_t kTscUpper = 0x30;
constexpr uint32_t kTscLower = 0x31;

/// @brief The GPU's reference-clock counter, in the timebase of the command
/// processor's and the shaders' timestamps.
class SmuioBlockModel final : public IpBlockModel {
public:
  explicit SmuioBlockModel(IpRegisterWindow registers)
      : IpBlockModel("the SMUIO reference-clock counter", std::move(registers)) {}
  std::vector<RegisterClaim> claims() const override { return {{kSegment, kTscUpper, 2}}; }
  bool reset() override {
    return registers_.define_read_only(kSegment, kTscUpper, 0) &&
           registers_.define_read_only(kSegment, kTscLower, 0);
  }
  void prepare_register_read(uint64_t byte_offset) override {
    if (byte_offset != registers_.resolve(kSegment, kTscUpper) &&
        byte_offset != registers_.resolve(kSegment, kTscLower)) {
      return;
    }
    const uint64_t now = amdgpu::gpu_timestamp(IsaFamily::Cdna5);
    registers_.write(kSegment, kTscUpper, static_cast<uint32_t>(now >> 32));
    registers_.write(kSegment, kTscLower, static_cast<uint32_t>(now));
  }
};

} // namespace

std::unique_ptr<IpBlockModel> make_gfx1250_smuio(const IpBlock &block, IpRegisterWindow registers) {
  if (!kSmuio1508Ip.matches(block) || block.instance != 0 ||
      block.register_bases.size() <= kSegment) {
    return nullptr;
  }
  return std::make_unique<SmuioBlockModel>(std::move(registers));
}

} // namespace rocjitsu
