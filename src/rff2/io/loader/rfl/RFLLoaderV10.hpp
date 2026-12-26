//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFLLoader.hpp"

namespace merutilm::rff2 {
    /** Version 7 to 10. It has the list of periods instead of the period matrix. */
    struct RFLLoaderV10 {
        static void load(std::ifstream &in, const RFFHeader &, RFFLocationBinary &location) {
            RFLLoader::readZoom(in, location);
            RFLLoader::readMaxIteration(in, location);
            RFLLoader::readCenter(in, location);
            readPeriods(in, location);
        }

        static void readPeriods(std::ifstream &in, RFFLocationBinary &location) {
            uint64_t levels;
            IOUtilities::readAndDecode(in, &levels);
            std::vector<itt::ref> periods(levels);
            IOUtilities::readAndDecode(in, &periods);
            setPeriods(location, periods);
        }

        static void setPeriods(RFFLocationBinary &location, const std::vector<itt::ref> &periods) {
            for (const itt::ref period: periods) {
                const size_t level = location.hnrePeriodRequests.appendNew();
                location.hnrePeriodRequests.getLevelPeriod(level).back() = period;
            }

            // the location is valid only if the level never goes down
            if (!periods.empty())
                location.hnreInterferenceTolerancePower = 0;
        }
    };
} // namespace merutilm::rff2
