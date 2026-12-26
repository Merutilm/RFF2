//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include <cmath>

#include "RFMLoaderV8.hpp"

namespace merutilm::rff2 {
    /** Version 5 and 6. The iterations are not logarithms, and the period is a 128-bit integer. */
    struct RFMLoaderV6 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
            RFMLoaderV8::readSize(in, map);
            readIterationInfo(in, map);
            readPixels(in, map);
            return true;
        }

        static void readIterationInfo(std::ifstream &in, RFFDynamicMapBinary &map) {
            uint64_t periodSize = 0;
            uint64_t maxIterationSize = 0;
            itt::uint128_t period;
            itt::uint128_t maxIteration;
            IOUtilities::readAndDecode(in, &periodSize);
            IOUtilities::readAndDecode(in, &period);
            IOUtilities::readAndDecode(in, &maxIterationSize);
            IOUtilities::readAndDecode(in, &maxIteration);
            map.period = dex(period);
            map.logMaxIteration = std::log10(static_cast<double>(maxIteration));
        }

        static void readPixels(std::ifstream &in, RFFDynamicMapBinary &map) {
            RFMLoaderV12::readPixels(in, map);

            for (double &iteration: map.logIterations) {
                iteration = std::log10(iteration);
            }
        }
    };
} // namespace merutilm::rff2
