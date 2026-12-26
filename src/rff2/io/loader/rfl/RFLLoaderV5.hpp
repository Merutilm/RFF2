//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFLLoaderV6.hpp"

namespace merutilm::rff2 {
    /** Version 5. It has no periods. */
    struct RFLLoaderV5 {
        static void load(std::ifstream &in, const RFFHeader &, RFFLocationBinary &location) {
            RFLLoader::readZoom(in, location);
            RFLLoaderV6::readMaxIteration(in, location);
            RFLLoader::readCenter(in, location);
        }
    };
} // namespace merutilm::rff2
