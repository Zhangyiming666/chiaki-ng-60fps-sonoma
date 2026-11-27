// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#pragma once

#include <array>
#include <cmath>
#include <cstddef>

class FrameGenSourceRate {
public:
    int rate() const { return effectiveRate; }

    void reset(int streamRate)
    {
        *this = FrameGenSourceRate{};
        effectiveRate = streamRate >= 50 ? 60 : 30;
    }

    void uniqueFrame(double pts)
    {
        const double delta = pts - previous;
        previous = pts;
        if (!std::isfinite(delta) || delta < 0.010 || delta > 0.080) {
            count = index = 0;
            sum = 0.0;
            return;
        }
        if (count == durations.size())
            sum -= durations[index];
        else
            ++count;
        durations[index] = delta;
        sum += delta;
        index = (index + 1) % durations.size();
        if (count < durations.size())
            return;
        const double observed = count / sum;
        if (observed > 51.0)
            effectiveRate = 60;
        else if (observed < 42.0)
            effectiveRate = 30;
    }

    static constexpr int generated(int source, int target, bool fourX)
    {
        if (source >= target)
            return 0;
        return source == 30 && target == 120 && fourX ? 3 : 1;
    }

private:
    std::array<double, 24> durations{};
    std::size_t count = 0;
    std::size_t index = 0;
    double sum = 0.0;
    double previous = -1.0;
    int effectiveRate = 30;
};
