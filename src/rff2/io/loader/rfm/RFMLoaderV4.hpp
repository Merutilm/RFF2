//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFMLoaderV6.hpp"

namespace merutilm::rff2 {
    /** Version 1 to 4. The period is a 64-bit integer. */
    struct RFMLoaderV4 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
            RFMLoaderV8::readSize(in, map);
            readIterationInfo(in, map);
            RFMLoaderV6::readPixels(in, map);
            return true;
        }

        static void readIterationInfo(std::ifstream &in, RFFDynamicMapBinary &map) {
            uint64_t period;
            uint64_t maxIteration;
            IOUtilities::readAndDecode(in, &period);
            IOUtilities::readAndDecode(in, &maxIteration);
            map.period = dex(period);
            map.logMaxIteration = std::log10(static_cast<double>(maxIteration));
        }
    };
} // namespace merutilm::rff2
