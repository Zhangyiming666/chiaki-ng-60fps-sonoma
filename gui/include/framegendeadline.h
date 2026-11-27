// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#pragma once

#include <cstdint>

namespace FrameGenDeadline {
using Micros = std::int64_t;

// Reserve render/submit time outside the measured flow and synthesis budget.
constexpr Micros renderReserve = 2000;
constexpr Micros defaultComputeBudget = 6000;

constexpr Micros realDue(Micros delivery, Micros sourceInterval)
{
    return delivery + sourceInterval / 2;
}

constexpr bool canStart(Micros now, Micros due, Micros computeBudget)
{
    return due - now >= computeBudget + renderReserve;
}

constexpr bool canSubmit(Micros now, Micros due)
{
    return due - now >= renderReserve;
}

constexpr bool enforceCutoff(int targetFps, bool lowLatency)
{
    return targetFps != 120 && lowLatency;
}

// Keep every remaining phase in throughput mode. The caller presents at
// most one phase per render and retains only the latest incoming source.
constexpr bool finishPhases(int targetFps, int nextIndex, int outputs)
{
    return targetFps == 120 && nextIndex < outputs;
}

constexpr bool realIsDue(Micros now, Micros due, Micros slack, bool newerReady)
{
    return newerReady || now + slack >= due;
}
}
