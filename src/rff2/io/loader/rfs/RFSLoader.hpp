//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include <fstream>

#include "../../../settings/ShaderSettings.h"

namespace merutilm::rff2 {
    /**
     * The current format, version 20. The older loaders call the functions of the newer loaders.
     * The function which ends with Base reads the part which is not changed for a long time.
     */
    struct RFSLoader {
        static void load(std::ifstream &in, ShaderSettings &settings);

        // palette
        static void readPalette(std::ifstream &in, ShdPaletteSettings &palette);
        static void readPaletteBase(std::ifstream &in, ShdPaletteSettings &palette);
        static void readColors(std::ifstream &in, ShdPaletteSettings &palette);
        static void readInteriorColor(std::ifstream &in, ShdPaletteSettings &palette);
        static void readPaletteIteration(std::ifstream &in, ShdPaletteSettings &palette);
        static void readPaletteAutoInterval(std::ifstream &in, ShdPaletteSettings &palette);
        static void readEqualize(std::ifstream &in, ShdPaletteSettings &palette);
        static void readLoopLevels(std::ifstream &in, ShdPaletteSettings &palette);
        static void readLevelVisibility(std::ifstream &in, ShdPaletteSettings &palette);
        static void readLevelList(std::ifstream &in, ShdPaletteSettings &palette);

        // stripe
        static void readStripe(std::ifstream &in, ShdStripeSettings &stripe);
        static void readStripeBase(std::ifstream &in, ShdStripeSettings &stripe);
        static void readStripeAutoInterval(std::ifstream &in, ShdStripeSettings &stripe);
        static void readLineWidth(std::ifstream &in, ShdStripeSettings &stripe);

        // surface
        static void readSurface(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readSurfaceBase(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readShadow(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readReflection(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readWave(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readMaterial(std::ifstream &in, ShdSurfaceSettings &surface);
        static void readStrand(std::ifstream &in, ShdSurfaceSettings &surface);

        // color and light
        static void readColor(std::ifstream &in, ShdColorSettings &color);
        static void readFog(std::ifstream &in, ShdFogSettings &fog);
        static void readBloom(std::ifstream &in, ShdBloomSettings &bloom);
        static void readBloomBase(std::ifstream &in, ShdBloomSettings &bloom);
        static void readLightEffects(std::ifstream &in, ShaderSettings &settings);
        static void readEdgeGlow(std::ifstream &in, ShdEdgeGlowSettings &edgeGlow);
        static void readLightRays(std::ifstream &in, ShdLightRaysSettings &lightRays);
        static void readLightRaysBase(std::ifstream &in, ShdLightRaysSettings &lightRays);
        static void readToneMapping(std::ifstream &in, ShdToneMappingSettings &toneMapping);

        // others
        static void readNoiseReduction(std::ifstream &in, ShdNoiseReductionSettings &noiseReduction);
        static void readFractal3D(std::ifstream &in, ShdFractal3DSettings &fractal3D);
        static void readAutoInterval(std::ifstream &in, ShdAutoIntervalSettings &autoInterval);
    };
} // namespace merutilm::rff2
