//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFMLoaderV12.hpp"

namespace merutilm::rff2 {
    /** Version 7 and 8. The size is a 16-bit integer. */
    struct RFMLoaderV8 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
            readSize(in, map);
            RFMLoader::readIterationInfo(in, map);
            RFMLoaderV12::readPixels(in, map);
            return true;
        }

        static void readSize(std::ifstream &in, RFFDynamicMapBinary &map) {
            uint16_t width;
            uint16_t height;
            IOUtilities::readAndDecode(in, &width);
            IOUtilities::readAndDecode(in, &height);
            IOUtilities::readAndDecode(in, &map.logZoom);
            map.width = width;
            map.height = height;
        }
    };
} // namespace merutilm::rff2
