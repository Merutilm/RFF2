//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFMLoaderV4.hpp"

namespace merutilm::rff2 {
    /** Version 0. It has no version number, and the zoom is a 32-bit float. */
    struct RFMLoaderV0 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &header, RFFDynamicMapBinary &map) {
            readSize(in, header, map);
            RFMLoaderV4::readIterationInfo(in, map);
            RFMLoaderV6::readPixels(in, map);
            return true;
        }

        static void readSize(std::ifstream &in, const RFFHeader &header, RFFDynamicMapBinary &map) {
            float logZoom;
            IOUtilities::readAndDecode(in, &logZoom);
            map.width = header.raw & 0xffffU;
            map.height = header.raw >> 16u;
            map.logZoom = logZoom;
        }
    };
} // namespace merutilm::rff2
