//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "../../RFFDynamicMapBinary.hpp"

namespace merutilm::rff2 {
    /** The current format, since version 13. The older loaders call the functions of the newer loaders. */
    struct RFMLoader {
        static constexpr uint32_t MAX_LEVELS = 4096;

        /** @return false if the file is broken */
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &header, RFFDynamicMapBinary &map);

        static void readSize(std::ifstream &in, RFFDynamicMapBinary &map);

        static void readIterationInfo(std::ifstream &in, RFFDynamicMapBinary &map);

        /** Reads the compressed arrays. (see BytePlaneCodec, PixelDictionary) */
        [[nodiscard]] static bool readPixels(std::ifstream &in, RFFDynamicMapBinary &map);
    };
} // namespace merutilm::rff2
