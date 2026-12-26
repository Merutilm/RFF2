//
// Created by Merutilm on 2025-06-25.
// Modified by Claude Opus 5.6 on 2026-12-23.
//

#include "RFFLocationBinary.hpp"

#include <array>
#include <utility>

#include "../app/IOUtilities.h"
#include "../constants/FileConstants.hpp"
#include "../constants/FractalConstants.hpp"
#include "loader/rfl/RFLLoader.hpp"
#include "loader/rfl/RFLLoaderV0.hpp"
#include "loader/rfl/RFLLoaderV10.hpp"
#include "loader/rfl/RFLLoaderV4.hpp"
#include "loader/rfl/RFLLoaderV5.hpp"
#include "loader/rfl/RFLLoaderV6.hpp"

namespace merutilm::rff2 {
    inline const RFFLocationBinary RFFLocationBinary::DEFAULT = RFFLocationBinary(
            0, "", "", 0, {}, Constants::Fractal::HNRE_INTERFERENCE_TOLERANCE_POWER);

    RFFLocationBinary::RFFLocationBinary(const double logZoom, std::string real, std::string imag,
                                         const double logMaxIteration, HNREPeriodMat hnrePeriodRequests,
                                         const uint8_t hnreInterferenceTolerancePower) :
        logZoom(logZoom), real(std::move(real)), imag(std::move(imag)), logMaxIteration(logMaxIteration),
        hnrePeriodRequests(std::move(hnrePeriodRequests)),
        hnreInterferenceTolerancePower(hnreInterferenceTolerancePower) {
        static_assert(RFFBinaryRequirements<RFFLocationBinary>);
    }


    RFFLocationBinary RFFLocationBinary::read(std::ifstream &in) {
        static constexpr std::array OLDER_LOADERS = {
                RFFLoaderEntry{0, &RFLLoaderV0::load}, RFFLoaderEntry{4, &RFLLoaderV4::load},
                RFFLoaderEntry{5, &RFLLoaderV5::load}, RFFLoaderEntry{6, &RFLLoaderV6::load},
                RFFLoaderEntry{10, &RFLLoaderV10::load}};

        const RFFHeader header = readHeader(in);
        const auto load = findLoader(header.version, OLDER_LOADERS, &RFLLoader::load);

        RFFLocationBinary location = DEFAULT;
        load(in, header, location);

        if (!location.hnrePeriodRequests.isNormalized()) {
            vkh::logger::log_err("Failed to load location! reason: invalid period matrix");
            return DEFAULT;
        }
        return location;
    }


    void RFFLocationBinary::exportAsKeyframe(const std::filesystem::path &dir) const {
        exportFile(*this, IOUtilities::generateFilename(dir, Constants::File::EXT_LOCATION, nullptr));
    }


    void RFFLocationBinary::write(std::ofstream &out) const {
        uint64_t len = 0;
        IOUtilities::encodeAndWrite(out, logZoom);
        IOUtilities::encodeAndWrite(out, logMaxIteration);
        len = real.length();
        IOUtilities::encodeAndWrite(out, len);
        IOUtilities::encodeAndWrite(out, real.data(), real.length());
        len = imag.length();
        IOUtilities::encodeAndWrite(out, len);
        IOUtilities::encodeAndWrite(out, imag.data(), imag.length());
        len = hnrePeriodRequests.levels();
        IOUtilities::encodeAndWrite(out, len);
        IOUtilities::encodeAndWrite(out, hnrePeriodRequests.getRaw());
        IOUtilities::encodeAndWrite(out, hnreInterferenceTolerancePower);
    }


} // namespace merutilm::rff2
