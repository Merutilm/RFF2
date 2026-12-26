//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFMLoaderV12.hpp"

namespace merutilm::rff2 {
    /** Version 9. It has no raw iterations. */
    struct RFMLoaderV9 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
            RFMLoader::readSize(in, map);
            RFMLoader::readIterationInfo(in, map);
            RFMLoaderV12::readPixels(in, map);
            return true;
        }
    };
} // namespace merutilm::rff2
