//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV18.hpp"

namespace merutilm::rff2 {
    /** Version 12 and 13. The palette is not equalized. */
    struct RFSLoaderV13 {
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
            RFSLoader::readColors(in, palette);
            RFSLoader::readInteriorColor(in, palette);
            RFSLoader::readPaletteIteration(in, palette);
            RFSLoader::readPaletteAutoInterval(in, palette);
            setEqualize(palette);
        }

        static void setEqualize(ShdPaletteSettings &palette) {
            palette.equalize = false;
            palette.trimRatio = 0;
        }
    };
} // namespace merutilm::rff2
