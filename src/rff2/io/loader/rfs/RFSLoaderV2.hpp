//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV3.hpp"

namespace merutilm::rff2 {
    /** Version 2. The wave starts from the origin. */
    struct RFSLoaderV2 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            RFSLoaderV3::readPalette(in, settings.palette);
            RFSLoader::readStripeBase(in, settings.stripe);
            readSurface(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloomBase(in, settings.bloom);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }

        static void readSurface(std::ifstream &in, ShdSurfaceSettings &surface) {
            RFSLoader::readShadow(in, surface);
            RFSLoader::readReflection(in, surface);
            surface.waveOffset = {};
            RFSLoader::readWave(in, surface);
        }
    };
} // namespace merutilm::rff2
