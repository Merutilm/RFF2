//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "../../../calc/rff_math.hpp"
#include "RFLLoader.hpp"

namespace merutilm::rff2 {
    /** Version 1 to 4. The max iteration is a 64-bit integer. */
    struct RFLLoaderV4 {
        static void load(std::ifstream &in, const RFFHeader &, RFFLocationBinary &location) {
            RFLLoader::readZoom(in, location);
            readMaxIteration(in, location);
            RFLLoader::readCenter(in, location);
        }

        static void readMaxIteration(std::ifstream &in, RFFLocationBinary &location) {
            uint64_t maxIteration;
            IOUtilities::readAndDecode(in, &maxIteration);
            location.logMaxIteration = rff_math::log10(static_cast<double>(maxIteration));
        }
    };
} // namespace merutilm::rff2
