// Copyright (c) 2026 Advanced Micro Devices, Inc.
// SPDX-License-Identifier: MIT

#pragma once

#include "rocjitsu/vm/amdgpu/pci/ip_block_model.h"
#include "rocjitsu/vm/amdgpu/pci/ip_discovery.h"

namespace rocjitsu {

std::unique_ptr<IpBlockModel> make_gfx1250_smuio(const IpBlock &block, IpRegisterWindow registers);

} // namespace rocjitsu
