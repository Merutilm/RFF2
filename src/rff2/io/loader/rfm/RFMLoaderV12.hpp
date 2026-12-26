//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFMLoader.hpp"

namespace merutilm::rff2 {
    /** Version 10 to 12. The arrays are not compressed. */
    struct RFMLoaderV12 {
        [[nodiscard]] static bool load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
            RFMLoader::readSize(in, map);
            RFMLoader::readIterationInfo(in, map);
            readPixels(in, map);
            readLevels(in, map);
            return true;
        }

        static void readPixels(std::ifstream &in, RFFDynamicMapBinary &map) {
            map.logIterations.resize(static_cast<size_t>(map.width) * map.height);
            IOUtilities::readAndDecode(in, &map.logIterations);
        }

        /** Only the raw iterations are dropped if they are broken. */
        static void readLevels(std::ifstream &in, RFFDynamicMapBinary &map) {
            uint32_t levels = 0;
            IOUtilities::readAndDecode(in, &levels);

            // a level at least doubles the period, so the larger one is a corrupted file
            if (!in.good() || levels == 0 || levels > RFMLoader::MAX_LEVELS)
                return;

            const size_t len = map.logIterations.size();
            std::vector<itt::ref> rawMat(HNREPeriodMat::offset(levels));
            std::vector<itt::ptb> iterations(len * levels);
            std::vector<double> decIterations(len);
            IOUtilities::readAndDecode(in, &rawMat);
            IOUtilities::readAndDecode(in, &iterations);
            IOUtilities::readAndDecode(in, &decIterations);
            if (!in.good())
                return;

            map.periodMat = HNREPeriodMat(std::move(rawMat), levels);
            map.iterations = std::move(iterations);
            map.decIterations = std::move(decIterations);
        }
    };
} // namespace merutilm::rff2
