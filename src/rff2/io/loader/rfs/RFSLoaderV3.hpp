//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV13.hpp"

namespace merutilm::rff2 {
    /** Version 3. The interior color is black. */
    struct RFSLoaderV3 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            readPalette(in, settings.palette);
            RFSLoader::readStripeBase(in, settings.stripe);
            RFSLoader::readSurfaceBase(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloomBase(in, settings.bloom);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }

        static void readPalette(std::ifstream &in, ShdPaletteSettings &palette) {
            RFSLoader::readColors(in, palette);
            palette.interiorColor = glm::vec4{0, 0, 0, 1};
            RFSLoader::readPaletteIteration(in, palette);
            RFSLoaderV13::setEqualize(palette);
        }
    };
} // namespace merutilm::rff2
