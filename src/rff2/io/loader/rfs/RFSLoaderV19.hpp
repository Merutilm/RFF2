//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoader.hpp"

namespace merutilm::rff2 {
    /** Version 19. It has no strands, and the light rays use the threshold of the bloom. */
    struct RFSLoaderV19 {
        static void load(std::ifstream &in, ShaderSettings &settings) {
            readPalette(in, settings.palette);
            readStripe(in, settings.stripe);
            readSurface(in, settings.surface);
            RFSLoader::readColor(in, settings.color);
            RFSLoader::readFog(in, settings.fog);
            RFSLoader::readBloom(in, settings.bloom);
            readLightEffects(in, settings);
            RFSLoader::readNoiseReduction(in, settings.noiseReduction);
            RFSLoader::readFractal3D(in, settings.fractal3D);
        }

        static void readPalette(std::ifstream &in, ShdPaletteSettings &palette) {
            RFSLoader::readPaletteBase(in, palette);
            RFSLoader::readLoopLevels(in, palette);
            RFSLoader::readLevelVisibility(in, palette);
            RFSLoader::readLevelList(in, palette);
        }

        static void readStripe(std::ifstream &in, ShdStripeSettings &stripe) {
            RFSLoader::readStripeBase(in, stripe);
            RFSLoader::readStripeAutoInterval(in, stripe);
            RFSLoader::readLineWidth(in, stripe);
        }

        static void readSurface(std::ifstream &in, ShdSurfaceSettings &surface) {
            RFSLoader::readSurfaceBase(in, surface);
            RFSLoader::readAutoInterval(in, surface.autoInterval);
            RFSLoader::readMaterial(in, surface);
        }

        static void readLightEffects(std::ifstream &in, ShaderSettings &settings) {
            RFSLoader::readEdgeGlow(in, settings.edgeGlow);
            settings.lightRays.threshold = settings.bloom.threshold;
            RFSLoader::readLightRaysBase(in, settings.lightRays);
            RFSLoader::readToneMapping(in, settings.toneMapping);
        }
    };
} // namespace merutilm::rff2
