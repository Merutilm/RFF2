//
// Created by Merutilm on 9/27/26.
// Modified by Claude Opus 5.6 on 2026-12-26.
//

#include "RFFShaderBinary.hpp"

#include <array>

#include "../preset/shader/bloom/ShdBloomPresets.hpp"
#include "../preset/shader/color/ShdColorPresets.hpp"
#include "../preset/shader/fog/ShdFogPresets.hpp"
#include "../preset/shader/palette/ShdLegacyPalettePresets.hpp"
#include "../preset/shader/stripe/ShdStripePresets.hpp"
#include "../preset/shader/surface/ShdSurfacePresets.hpp"
#include "loader/rfs/RFSLoader.hpp"
#include "loader/rfs/RFSLoaderV1.hpp"
#include "loader/rfs/RFSLoaderV11.hpp"
#include "loader/rfs/RFSLoaderV13.hpp"
#include "loader/rfs/RFSLoaderV14.hpp"
#include "loader/rfs/RFSLoaderV15.hpp"
#include "loader/rfs/RFSLoaderV16.hpp"
#include "loader/rfs/RFSLoaderV17.hpp"
#include "loader/rfs/RFSLoaderV18.hpp"
#include "loader/rfs/RFSLoaderV19.hpp"
#include "loader/rfs/RFSLoaderV2.hpp"
#include "loader/rfs/RFSLoaderV3.hpp"

namespace merutilm::rff2 {

    const RFFShaderBinary RFFShaderBinary::DEFAULT =
            RFFShaderBinary{ShaderSettings{.palette =
                                                   ShdLegacyPalettePresets(ShdLegacyPalettePresets::Type::LONG_RANDOM_64)
                                                           .genPalette(),
                                           .stripe = ShdStripePresets(ShdStripePresets::Type::DISABLED).genStripe(),
                                           .surface = ShdSurfacePresets(ShdSurfacePresets::Type::DISABLED).genSurface(),
                                           .color = ShdColorPresets(ShdColorPresets::Type::DISABLED).genColor(),
                                           .fog = ShdFogPresets(ShdFogPresets::Type::DISABLED).genFog(),
                                           .bloom = ShdBloomPresets(ShdBloomPresets::Type::DISABLED).genBloom(),
                                           .noiseReduction = {true, 2, 0.1f},
                                           .fractal3D = {false, 85, 0, 1, 0, 10.f}

            }};

    RFFShaderBinary::RFFShaderBinary(ShaderSettings shaderSettings) : shaderSettings(std::move(shaderSettings)) {
        static_assert(RFFBinaryRequirements<RFFShaderBinary>);
    }

    RFFShaderBinary RFFShaderBinary::read(std::ifstream &in) {
        static constexpr std::array OLDER_LOADERS = {
                RFFLoaderEntry{1, &RFSLoaderV1::load},   RFFLoaderEntry{2, &RFSLoaderV2::load},
                RFFLoaderEntry{3, &RFSLoaderV3::load},   RFFLoaderEntry{11, &RFSLoaderV11::load},
                RFFLoaderEntry{13, &RFSLoaderV13::load}, RFFLoaderEntry{14, &RFSLoaderV14::load},
                RFFLoaderEntry{15, &RFSLoaderV15::load}, RFFLoaderEntry{16, &RFSLoaderV16::load},
                RFFLoaderEntry{17, &RFSLoaderV17::load}, RFFLoaderEntry{18, &RFSLoaderV18::load},
                RFFLoaderEntry{19, &RFSLoaderV19::load}};

        const uint32_t version = readHeader(in).version;
        assert(version > 0);
        const auto load = findLoader(version, OLDER_LOADERS, &RFSLoader::load);

        ShaderSettings shaderSettings;
        load(in, shaderSettings);
        return RFFShaderBinary(std::move(shaderSettings));
    }


    void RFFShaderBinary::write(std::ofstream &out) const {

        const auto &palette = shaderSettings.palette;
        IOUtilities::encodeAndWrite(out, palette.colors.size());
        IOUtilities::encodeAndWrite(out, palette.colors);
        IOUtilities::encodeAndWrite(out, palette.interiorColor);
        IOUtilities::encodeAndWrite(out, palette.iterationColoring);
        IOUtilities::encodeAndWrite(out, palette.singleIterationColoring);
        IOUtilities::encodeAndWrite(out, palette.iterationInterval);
        IOUtilities::encodeAndWrite(out, palette.offsetRatio);
        IOUtilities::encodeAndWrite(out, palette.animationSpeed);
        writeAutoIntervalSettings(out, palette.autoInterval);
        IOUtilities::encodeAndWrite(out, palette.autoIntervalCycles);
        IOUtilities::encodeAndWrite(out, palette.equalize);
        IOUtilities::encodeAndWrite(out, palette.trimRatio);
        writePaletteLevels(out, palette);
        IOUtilities::encodeAndWrite(out, palette.strandBend);

        const auto &stripe = shaderSettings.stripe;
        IOUtilities::encodeAndWrite(out, stripe.stripeType);
        IOUtilities::encodeAndWrite(out, stripe.firstInterval);
        IOUtilities::encodeAndWrite(out, stripe.secondInterval);
        IOUtilities::encodeAndWrite(out, stripe.opacity);
        IOUtilities::encodeAndWrite(out, stripe.offset);
        IOUtilities::encodeAndWrite(out, stripe.animationSpeed);
        IOUtilities::encodeAndWrite(out, stripe.iterationColoring);
        writeAutoIntervalSettings(out, stripe.autoInterval);
        IOUtilities::encodeAndWrite(out, stripe.firstIntervalCycles);
        IOUtilities::encodeAndWrite(out, stripe.secondIntervalCycles);
        IOUtilities::encodeAndWrite(out, stripe.lineWidth);
        IOUtilities::encodeAndWrite(out, stripe.strandBend);

        const auto &surface = shaderSettings.surface;
        IOUtilities::encodeAndWrite(out, surface.depth);
        IOUtilities::encodeAndWrite(out, surface.shadowBrightness);
        IOUtilities::encodeAndWrite(out, surface.shadowOpacity);
        IOUtilities::encodeAndWrite(out, surface.lightZenith);
        IOUtilities::encodeAndWrite(out, surface.lightAzimuth);
        IOUtilities::encodeAndWrite(out, surface.lightSharpness);
        IOUtilities::encodeAndWrite(out, surface.lightStrength);
        IOUtilities::encodeAndWrite(out, surface.distortionStrength);
        IOUtilities::encodeAndWrite(out, surface.reflectionRatio);
        IOUtilities::encodeAndWrite(out, surface.refractionRatio);
        IOUtilities::encodeAndWrite(out, surface.waveFrequency);
        IOUtilities::encodeAndWrite(out, surface.waveOffset);
        IOUtilities::encodeAndWrite(out, surface.waveSpeed);
        IOUtilities::encodeAndWrite(out, surface.waveStrength);
        writeAutoIntervalSettings(out, surface.autoInterval);
        IOUtilities::encodeAndWrite(out, surface.iridescenceStrength);
        IOUtilities::encodeAndWrite(out, surface.iridescenceThickness);
        IOUtilities::encodeAndWrite(out, surface.iridescenceVariation);
        IOUtilities::encodeAndWrite(out, surface.metallicStrength);
        IOUtilities::encodeAndWrite(out, surface.metallicRoughness);
        IOUtilities::encodeAndWrite(out, surface.strandRelief);
        IOUtilities::encodeAndWrite(out, surface.strandCount);
        IOUtilities::encodeAndWrite(out, surface.strandDetail);

        const auto &color = shaderSettings.color;
        IOUtilities::encodeAndWrite(out, color.gamma);
        IOUtilities::encodeAndWrite(out, color.exposure);
        IOUtilities::encodeAndWrite(out, color.hue);
        IOUtilities::encodeAndWrite(out, color.saturation);
        IOUtilities::encodeAndWrite(out, color.brightness);
        IOUtilities::encodeAndWrite(out, color.contrast);

        const auto &fog = shaderSettings.fog;
        IOUtilities::encodeAndWrite(out, fog.radius);
        IOUtilities::encodeAndWrite(out, fog.opacity);

        const auto &bloom = shaderSettings.bloom;
        IOUtilities::encodeAndWrite(out, bloom.threshold);
        IOUtilities::encodeAndWrite(out, bloom.radius);
        IOUtilities::encodeAndWrite(out, bloom.softness);
        IOUtilities::encodeAndWrite(out, bloom.intensity);
        IOUtilities::encodeAndWrite(out, bloom.saturation);

        const auto &edgeGlow = shaderSettings.edgeGlow;
        IOUtilities::encodeAndWrite(out, edgeGlow.strength);
        IOUtilities::encodeAndWrite(out, edgeGlow.depth);
        IOUtilities::encodeAndWrite(out, edgeGlow.sharpness);
        IOUtilities::encodeAndWrite(out, edgeGlow.color);
        writeAutoIntervalSettings(out, edgeGlow.autoInterval);

        const auto &lightRays = shaderSettings.lightRays;
        IOUtilities::encodeAndWrite(out, lightRays.threshold);
        IOUtilities::encodeAndWrite(out, lightRays.intensity);
        IOUtilities::encodeAndWrite(out, lightRays.length);
        IOUtilities::encodeAndWrite(out, lightRays.decay);
        IOUtilities::encodeAndWrite(out, lightRays.center);

        const auto &toneMapping = shaderSettings.toneMapping;
        IOUtilities::encodeAndWrite(out, toneMapping.knee);

        const auto &noiseReduction = shaderSettings.noiseReduction;
        IOUtilities::encodeAndWrite(out, noiseReduction.use);
        IOUtilities::encodeAndWrite(out, noiseReduction.similarCountThreshold);
        IOUtilities::encodeAndWrite(out, noiseReduction.differenceThreshold);

        const auto &fractal3d = shaderSettings.fractal3D;
        IOUtilities::encodeAndWrite(out, fractal3d.use);
        IOUtilities::encodeAndWrite(out, fractal3d.altitude);
        IOUtilities::encodeAndWrite(out, fractal3d.rotation);
        IOUtilities::encodeAndWrite(out, fractal3d.distance);
        IOUtilities::encodeAndWrite(out, fractal3d.baseIteration);
        IOUtilities::encodeAndWrite(out, fractal3d.depthDivisor);
    }

    void RFFShaderBinary::writePaletteLevels(std::ofstream &out, const ShdPaletteSettings &palette) {
        IOUtilities::encodeAndWrite(out, palette.loopLevels);

        IOUtilities::encodeAndWrite(out, palette.visibleBegin);
        IOUtilities::encodeAndWrite(out, palette.visibleEnd);
        IOUtilities::encodeAndWrite(out, palette.hiddenBegin);
        IOUtilities::encodeAndWrite(out, palette.hiddenEnd);

        IOUtilities::encodeAndWrite(out, static_cast<uint64_t>(palette.levels.size()));
        for (const ShdPaletteLevel &level: palette.levels) {
            IOUtilities::encodeAndWrite(out, level.colorOffset);
            IOUtilities::encodeAndWrite(out, level.periodMultiplier);
            IOUtilities::encodeAndWrite(out, level.powerBase);
            IOUtilities::encodeAndWrite(out, level.powerCount);
            IOUtilities::encodeAndWrite(out, level.opacity);
            IOUtilities::encodeAndWrite(out, level.offsetRatio);
            IOUtilities::encodeAndWrite(out, level.animationRatio);
            IOUtilities::encodeAndWrite(out, level.source);
            IOUtilities::encodeAndWrite(out, level.wave.center);
            IOUtilities::encodeAndWrite(out, level.wave.amplitude);
            IOUtilities::encodeAndWrite(out, level.wave.frequency);
            IOUtilities::encodeAndWrite(out, level.wave.phase);
            IOUtilities::encodeAndWrite(out, level.gradient.colorSpace);
            IOUtilities::encodeAndWrite(out, static_cast<uint64_t>(level.gradient.keys.size()));
            for (const ShdGradientKey &key: level.gradient.keys) {
                IOUtilities::encodeAndWrite(out, key.position);
                IOUtilities::encodeAndWrite(out, key.color);
                IOUtilities::encodeAndWrite(out, key.interpolation);
            }
        }
    }

    void RFFShaderBinary::writeAutoIntervalSettings(std::ofstream &out, const ShdAutoIntervalSettings &autoInterval) {

        IOUtilities::encodeAndWrite(out, autoInterval.use);
        IOUtilities::encodeAndWrite(out, autoInterval.minLogInterval);
        IOUtilities::encodeAndWrite(out, autoInterval.maxLogInterval);
    }

} // namespace merutilm::rff2
