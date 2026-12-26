//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#include "RFSLoader.hpp"

#include "../../../app/IOUtilities.h"
#include "../../../constants/FractalConstants.hpp"
#include "vulkan-helper/base/vkh.hpp"

namespace merutilm::rff2 {
    void RFSLoader::load(std::ifstream &in, ShaderSettings &settings) {
        readPalette(in, settings.palette);
        readStripe(in, settings.stripe);
        readSurface(in, settings.surface);
        readColor(in, settings.color);
        readFog(in, settings.fog);
        readBloom(in, settings.bloom);
        readLightEffects(in, settings);
        readNoiseReduction(in, settings.noiseReduction);
        readFractal3D(in, settings.fractal3D);
    }

    void RFSLoader::readPalette(std::ifstream &in, ShdPaletteSettings &palette) {
        readPaletteBase(in, palette);
        readLoopLevels(in, palette);
        readLevelVisibility(in, palette);
        readLevelList(in, palette);
        IOUtilities::readAndDecode(in, &palette.strandBend);
    }

    void RFSLoader::readPaletteBase(std::ifstream &in, ShdPaletteSettings &palette) {
        readColors(in, palette);
        readInteriorColor(in, palette);
        readPaletteIteration(in, palette);
        readPaletteAutoInterval(in, palette);
        readEqualize(in, palette);
    }

    void RFSLoader::readColors(std::ifstream &in, ShdPaletteSettings &palette) {
        uint64_t len;
        IOUtilities::readAndDecode(in, &len);

        palette.colors.resize(len);
        IOUtilities::readAndDecode(in, &palette.colors);
    }

    void RFSLoader::readInteriorColor(std::ifstream &in, ShdPaletteSettings &palette) {
        IOUtilities::readAndDecode(in, &palette.interiorColor);
    }

    void RFSLoader::readPaletteIteration(std::ifstream &in, ShdPaletteSettings &palette) {
        IOUtilities::readAndDecode(in, &palette.iterationColoring);
        IOUtilities::readAndDecode(in, &palette.singleIterationColoring);
        IOUtilities::readAndDecode(in, &palette.iterationInterval);
        IOUtilities::readAndDecode(in, &palette.offsetRatio);
        IOUtilities::readAndDecode(in, &palette.animationSpeed);
    }

    void RFSLoader::readPaletteAutoInterval(std::ifstream &in, ShdPaletteSettings &palette) {
        readAutoInterval(in, palette.autoInterval);
        IOUtilities::readAndDecode(in, &palette.autoIntervalCycles);
    }

    void RFSLoader::readEqualize(std::ifstream &in, ShdPaletteSettings &palette) {
        IOUtilities::readAndDecode(in, &palette.equalize);
        IOUtilities::readAndDecode(in, &palette.trimRatio);
    }

    void RFSLoader::readLoopLevels(std::ifstream &in, ShdPaletteSettings &palette) {
        IOUtilities::readAndDecode(in, &palette.loopLevels);
    }

    void RFSLoader::readLevelVisibility(std::ifstream &in, ShdPaletteSettings &palette) {
        IOUtilities::readAndDecode(in, &palette.visibleBegin);
        IOUtilities::readAndDecode(in, &palette.visibleEnd);
        IOUtilities::readAndDecode(in, &palette.hiddenBegin);
        IOUtilities::readAndDecode(in, &palette.hiddenEnd);
    }

    void RFSLoader::readLevelList(std::ifstream &in, ShdPaletteSettings &palette) {
        uint64_t count = 0;
        IOUtilities::readAndDecode(in, &count);
        std::vector<ShdPaletteLevel> levels(std::min<uint64_t>(count, Constants::Fractal::MAX_PALETTE_LEVELS));
        bool valid = !levels.empty() && count == levels.size();
        for (size_t i = 0; i < levels.size(); ++i) {
            ShdPaletteLevel &level = levels[i];
            IOUtilities::readAndDecode(in, &level.colorOffset);
            IOUtilities::readAndDecode(in, &level.periodMultiplier);
            IOUtilities::readAndDecode(in, &level.powerBase);
            IOUtilities::readAndDecode(in, &level.powerCount);
            IOUtilities::readAndDecode(in, &level.opacity);
            IOUtilities::readAndDecode(in, &level.offsetRatio);
            IOUtilities::readAndDecode(in, &level.animationRatio);
            IOUtilities::readAndDecode(in, &level.source);
            IOUtilities::readAndDecode(in, &level.wave.center);
            IOUtilities::readAndDecode(in, &level.wave.amplitude);
            IOUtilities::readAndDecode(in, &level.wave.frequency);
            IOUtilities::readAndDecode(in, &level.wave.phase);
            IOUtilities::readAndDecode(in, &level.gradient.colorSpace);
            uint64_t keys = 0;
            IOUtilities::readAndDecode(in, &keys);
            valid &= keys <= Constants::Fractal::MAX_GRADIENT_KEYS;
            level.gradient.keys.resize(valid ? keys : 0);
            for (ShdGradientKey &key: level.gradient.keys) {
                IOUtilities::readAndDecode(in, &key.position);
                IOUtilities::readAndDecode(in, &key.color);
                IOUtilities::readAndDecode(in, &key.interpolation);
            }
            // every level must have its own colors
            valid &= level.colorOffset < palette.colors.size() &&
                     (i == 0 ? level.colorOffset == 0 : level.colorOffset > levels[i - 1].colorOffset);
        }
        if (valid)
            palette.levels = std::move(levels);
        else
            vkh::logger::log_err("The levels of the palette are broken");
    }

    void RFSLoader::readStripe(std::ifstream &in, ShdStripeSettings &stripe) {
        readStripeBase(in, stripe);
        readStripeAutoInterval(in, stripe);
        readLineWidth(in, stripe);
        IOUtilities::readAndDecode(in, &stripe.strandBend);
    }

    void RFSLoader::readStripeBase(std::ifstream &in, ShdStripeSettings &stripe) {
        IOUtilities::readAndDecode(in, &stripe.stripeType);
        IOUtilities::readAndDecode(in, &stripe.firstInterval);
        IOUtilities::readAndDecode(in, &stripe.secondInterval);
        IOUtilities::readAndDecode(in, &stripe.opacity);
        IOUtilities::readAndDecode(in, &stripe.offset);
        IOUtilities::readAndDecode(in, &stripe.animationSpeed);
        IOUtilities::readAndDecode(in, &stripe.iterationColoring);
    }

    void RFSLoader::readStripeAutoInterval(std::ifstream &in, ShdStripeSettings &stripe) {
        readAutoInterval(in, stripe.autoInterval);
        IOUtilities::readAndDecode(in, &stripe.firstIntervalCycles);
        IOUtilities::readAndDecode(in, &stripe.secondIntervalCycles);
    }

    void RFSLoader::readLineWidth(std::ifstream &in, ShdStripeSettings &stripe) {
        IOUtilities::readAndDecode(in, &stripe.lineWidth);
    }

    void RFSLoader::readSurface(std::ifstream &in, ShdSurfaceSettings &surface) {
        readSurfaceBase(in, surface);
        readAutoInterval(in, surface.autoInterval);
        readMaterial(in, surface);
        readStrand(in, surface);
    }

    void RFSLoader::readSurfaceBase(std::ifstream &in, ShdSurfaceSettings &surface) {
        readShadow(in, surface);
        readReflection(in, surface);
        IOUtilities::readAndDecode(in, &surface.waveOffset);
        readWave(in, surface);
    }

    void RFSLoader::readShadow(std::ifstream &in, ShdSurfaceSettings &surface) {
        IOUtilities::readAndDecode(in, &surface.depth);
        IOUtilities::readAndDecode(in, &surface.shadowBrightness);
        IOUtilities::readAndDecode(in, &surface.shadowOpacity);
        IOUtilities::readAndDecode(in, &surface.lightZenith);
        IOUtilities::readAndDecode(in, &surface.lightAzimuth);
    }

    void RFSLoader::readReflection(std::ifstream &in, ShdSurfaceSettings &surface) {
        IOUtilities::readAndDecode(in, &surface.lightSharpness);
        IOUtilities::readAndDecode(in, &surface.lightStrength);
        IOUtilities::readAndDecode(in, &surface.distortionStrength);
        IOUtilities::readAndDecode(in, &surface.reflectionRatio);
        IOUtilities::readAndDecode(in, &surface.refractionRatio);
        IOUtilities::readAndDecode(in, &surface.waveFrequency);
    }

    void RFSLoader::readWave(std::ifstream &in, ShdSurfaceSettings &surface) {
        IOUtilities::readAndDecode(in, &surface.waveSpeed);
        IOUtilities::readAndDecode(in, &surface.waveStrength);
    }

    void RFSLoader::readMaterial(std::ifstream &in, ShdSurfaceSettings &surface) {
        IOUtilities::readAndDecode(in, &surface.iridescenceStrength);
        IOUtilities::readAndDecode(in, &surface.iridescenceThickness);
        IOUtilities::readAndDecode(in, &surface.iridescenceVariation);
        IOUtilities::readAndDecode(in, &surface.metallicStrength);
        IOUtilities::readAndDecode(in, &surface.metallicRoughness);
    }

    void RFSLoader::readStrand(std::ifstream &in, ShdSurfaceSettings &surface) {
        IOUtilities::readAndDecode(in, &surface.strandRelief);
        IOUtilities::readAndDecode(in, &surface.strandCount);
        IOUtilities::readAndDecode(in, &surface.strandDetail);
    }

    void RFSLoader::readColor(std::ifstream &in, ShdColorSettings &color) {
        IOUtilities::readAndDecode(in, &color.gamma);
        IOUtilities::readAndDecode(in, &color.exposure);
        IOUtilities::readAndDecode(in, &color.hue);
        IOUtilities::readAndDecode(in, &color.saturation);
        IOUtilities::readAndDecode(in, &color.brightness);
        IOUtilities::readAndDecode(in, &color.contrast);
    }

    void RFSLoader::readFog(std::ifstream &in, ShdFogSettings &fog) {
        IOUtilities::readAndDecode(in, &fog.radius);
        IOUtilities::readAndDecode(in, &fog.opacity);
    }

    void RFSLoader::readBloom(std::ifstream &in, ShdBloomSettings &bloom) {
        readBloomBase(in, bloom);
        IOUtilities::readAndDecode(in, &bloom.saturation);
    }

    void RFSLoader::readBloomBase(std::ifstream &in, ShdBloomSettings &bloom) {
        IOUtilities::readAndDecode(in, &bloom.threshold);
        IOUtilities::readAndDecode(in, &bloom.radius);
        IOUtilities::readAndDecode(in, &bloom.softness);
        IOUtilities::readAndDecode(in, &bloom.intensity);
    }

    void RFSLoader::readLightEffects(std::ifstream &in, ShaderSettings &settings) {
        readEdgeGlow(in, settings.edgeGlow);
        readLightRays(in, settings.lightRays);
        readToneMapping(in, settings.toneMapping);
    }

    void RFSLoader::readEdgeGlow(std::ifstream &in, ShdEdgeGlowSettings &edgeGlow) {
        IOUtilities::readAndDecode(in, &edgeGlow.strength);
        IOUtilities::readAndDecode(in, &edgeGlow.depth);
        IOUtilities::readAndDecode(in, &edgeGlow.sharpness);
        IOUtilities::readAndDecode(in, &edgeGlow.color);
        readAutoInterval(in, edgeGlow.autoInterval);
    }

    void RFSLoader::readLightRays(std::ifstream &in, ShdLightRaysSettings &lightRays) {
        IOUtilities::readAndDecode(in, &lightRays.threshold);
        readLightRaysBase(in, lightRays);
    }

    void RFSLoader::readLightRaysBase(std::ifstream &in, ShdLightRaysSettings &lightRays) {
        IOUtilities::readAndDecode(in, &lightRays.intensity);
        IOUtilities::readAndDecode(in, &lightRays.length);
        IOUtilities::readAndDecode(in, &lightRays.decay);
        IOUtilities::readAndDecode(in, &lightRays.center);
    }

    void RFSLoader::readToneMapping(std::ifstream &in, ShdToneMappingSettings &toneMapping) {
        IOUtilities::readAndDecode(in, &toneMapping.knee);
    }

    void RFSLoader::readNoiseReduction(std::ifstream &in, ShdNoiseReductionSettings &noiseReduction) {
        IOUtilities::readAndDecode(in, &noiseReduction.use);
        IOUtilities::readAndDecode(in, &noiseReduction.similarCountThreshold);
        IOUtilities::readAndDecode(in, &noiseReduction.differenceThreshold);
    }

    void RFSLoader::readFractal3D(std::ifstream &in, ShdFractal3DSettings &fractal3D) {
        IOUtilities::readAndDecode(in, &fractal3D.use);
        IOUtilities::readAndDecode(in, &fractal3D.altitude);
        IOUtilities::readAndDecode(in, &fractal3D.rotation);
        IOUtilities::readAndDecode(in, &fractal3D.distance);
        IOUtilities::readAndDecode(in, &fractal3D.baseIteration);
        IOUtilities::readAndDecode(in, &fractal3D.depthDivisor);
    }

    void RFSLoader::readAutoInterval(std::ifstream &in, ShdAutoIntervalSettings &autoInterval) {
        IOUtilities::readAndDecode(in, &autoInterval.use);
        IOUtilities::readAndDecode(in, &autoInterval.minLogInterval);
        IOUtilities::readAndDecode(in, &autoInterval.maxLogInterval);
    }
} // namespace merutilm::rff2
