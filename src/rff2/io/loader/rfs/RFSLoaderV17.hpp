//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV18.hpp"

namespace merutilm::rff2 {
    /** Version 17. The visible range of the palette levels is fixed. */
    struct RFSLoaderV17 {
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
            RFSLoader::readLoopLevels(in, palette);
            setLevelVisibility(palette);
            RFSLoader::readLevelList(in, palette);
        }

        /** The opacity of the levels has no effect in the older version. */
        static void setLevelVisibility(ShdPaletteSettings &palette) {
            palette.visibleBegin = 100;
            palette.visibleEnd = 1000;
            palette.hiddenBegin = 10;
            palette.hiddenEnd = 100;
        }
    };
} // namespace merutilm::rff2
