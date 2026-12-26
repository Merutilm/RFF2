//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV17.hpp"

namespace merutilm::rff2 {
    /** Version 15. The palette levels are not repeated. */
    struct RFSLoaderV15 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            readPalette(in, settings.palette);
            RFSLoaderV18::readStripe(in, settings.stripe);
            RFSLoaderV18::readSurface(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloomBase(in, settings.bloom);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }

        static void readPalette(std::ifstream &in, ShdPaletteSettings &palette) {
            RFSLoader::readPaletteBase(in, palette);
            in.ignore(sizeof(bool));
            RFSLoaderV17::setLevelVisibility(palette);
            RFSLoader::readLevelList(in, palette);
        }
    };
} // namespace merutilm::rff2
