//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "../../RFFLocationBinary.hpp"

namespace merutilm::rff2 {
    /** The current format, since version 11. The older loaders call the functions of the newer loaders. */
    struct RFLLoader {
        static void load(std::ifstream &in, const RFFHeader &header, RFFLocationBinary &location);

        static void readZoom(std::ifstream &in, RFFLocationBinary &location);

        static void readMaxIteration(std::ifstream &in, RFFLocationBinary &location);

        static void readCenter(std::ifstream &in, RFFLocationBinary &location);

        static void readPeriods(std::ifstream &in, RFFLocationBinary &location);

    private:
        [[nodiscard]] static std::string readString(std::ifstream &in);
    };
} // namespace merutilm::rff2
