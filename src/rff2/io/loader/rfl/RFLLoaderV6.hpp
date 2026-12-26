//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "../../../calc/rff_math.hpp"
#include "RFLLoaderV10.hpp"

namespace merutilm::rff2 {
    /** Version 6. The iterations are 128-bit integers. */
    struct RFLLoaderV6 {
        static void load(std::ifstream &in, const RFFHeader &, RFFLocationBinary &location) {
            RFLLoader::readZoom(in, location);
            readMaxIteration(in, location);
            RFLLoader::readCenter(in, location);
            readPeriods(in, location);
        }

        static void readMaxIteration(std::ifstream &in, RFFLocationBinary &location) {
            uint64_t size = 0;
            itt::uint128_t maxIteration;
            IOUtilities::readAndDecode(in, &size);
            IOUtilities::readAndDecode(in, &maxIteration);
            location.logMaxIteration = rff_math::log10(static_cast<double>(maxIteration));
        }

        static void readPeriods(std::ifstream &in, RFFLocationBinary &location) {
            uint64_t levels;
            IOUtilities::readAndDecode(in, &levels);
            std::vector<itt::uint128_t> raw(levels);
            IOUtilities::readAndDecode(in, &raw);

            std::vector<itt::ref> periods(levels);
            for (uint64_t i = 0; i < levels; ++i) {
                periods[i] = static_cast<itt::ref>(raw[i]);
            }
            RFLLoaderV10::setPeriods(location, periods);
        }
    };
} // namespace merutilm::rff2
