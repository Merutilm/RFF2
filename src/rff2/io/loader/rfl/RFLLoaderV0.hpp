//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include <bit>

#include "RFLLoaderV4.hpp"

namespace merutilm::rff2 {
    /** Version 0. It has no version number, and the zoom is a 32-bit float. */
    struct RFLLoaderV0 {
        static void load(std::ifstream &in, const RFFHeader &header, RFFLocationBinary &location) {
            readZoom(header, location);
            RFLLoaderV4::readMaxIteration(in, location);
            RFLLoader::readCenter(in, location);
        }

        static void readZoom(const RFFHeader &header, RFFLocationBinary &location) {
            location.logZoom = std::bit_cast<float>(header.raw);
        }
    };
} // namespace merutilm::rff2
