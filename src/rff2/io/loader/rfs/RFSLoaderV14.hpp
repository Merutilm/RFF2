//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV18.hpp"

namespace merutilm::rff2 {
    /** Version 14. The palette has only one level. */
    struct RFSLoaderV14 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            RFSLoader::readPaletteBase(in, settings.palette);
            RFSLoaderV18::readStripe(in, settings.stripe);
            RFSLoaderV18::readSurface(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloomBase(in, settings.bloom);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }
    };
} // namespace merutilm::rff2
