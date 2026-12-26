//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV19.hpp"

namespace merutilm::rff2 {
    /** Version 18. It has no line width, no material, and no light effects. */
    struct RFSLoaderV18 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            RFSLoaderV19::readPalette(in, settings.palette);
            readStripe(in, settings.stripe);
            readSurface(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloomBase(in, settings.bloom);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }

        static void readStripe(std::ifstream &in, ShdStripeSettings &stripe) {
            RFSLoader::readStripeBase(in, stripe);
            RFSLoader::readStripeAutoInterval(in, stripe);
        }

        static void readSurface(std::ifstream &in, ShdSurfaceSettings &surface) {
            RFSLoader::readSurfaceBase(in, surface);
            RFSLoader::readAutoInterval(in, surface.autoInterval);
        }
    };
} // namespace merutilm::rff2
