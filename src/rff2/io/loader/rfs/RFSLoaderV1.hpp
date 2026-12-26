//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include "RFSLoaderV3.hpp"

namespace merutilm::rff2 {
    /** Version 1. It has no reflection and no wave. */
    struct RFSLoaderV1 {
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
            surface.lightSharpness = 64;
            surface.lightStrength = 0;
            surface.distortionStrength = 0;
            surface.reflectionRatio = 0.04f;
            surface.refractionRatio = 1.5f;
            surface.waveFrequency = 1;
            surface.waveOffset = {};
            surface.waveSpeed = 1;
            surface.waveStrength = 0;
        }
    };
} // namespace merutilm::rff2
