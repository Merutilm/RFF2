//
// Created by Merutilm on 2025-05-08.
// Modified by Claude Opus 5.6 on 2026-12-23.
//

#include "RFFDynamicMapBinary.hpp"

#include <array>
#include <filesystem>
#include <fstream>
#include <span>

#include "../app/IOUtilities.h"
#include "../constants/Constants.hpp"
#include "BytePlaneCodec.hpp"
#include "PixelDictionary.hpp"
#include "loader/rfm/RFMLoader.hpp"
#include "loader/rfm/RFMLoaderV0.hpp"
#include "loader/rfm/RFMLoaderV12.hpp"
#include "loader/rfm/RFMLoaderV4.hpp"
#include "loader/rfm/RFMLoaderV6.hpp"
#include "loader/rfm/RFMLoaderV8.hpp"
#include "loader/rfm/RFMLoaderV9.hpp"

namespace merutilm::rff2 {

    inline const RFFDynamicMapBinary RFFDynamicMapBinary::DEFAULT =
            RFFDynamicMapBinary(0, dex(0), 0, std::vector<double>(), 0, 0);

    RFFDynamicMapBinary::RFFDynamicMapBinary(const double logZoom, const dex period, const double logMaxIteration,
                                             std::vector<double> logIterations, const uint32_t width,
                                             const uint32_t height, HNREPeriodMat periodMat,
                                             std::vector<itt::ptb> iterations, std::vector<double> decIterations) :
        RFFMapBinary(logZoom), period(period), logMaxIteration(logMaxIteration),
        logIterations(std::move(logIterations)), width(width), height(height),
        periodMat(std::move(periodMat)), iterations(std::move(iterations)), decIterations(std::move(decIterations)) {
        static_assert(RFFBinaryRequirements<RFFDynamicMapBinary>);
    }

    bool RFFDynamicMapBinary::hasRawIterations() const {
        const size_t len = static_cast<size_t>(width) * height;
        return periodMat.levels() > 0 && iterations.size() == len * periodMat.levels() && decIterations.size() == len;
    }


    RFFDynamicMapBinary RFFDynamicMapBinary::read(std::ifstream &in) {
        static constexpr std::array OLDER_LOADERS = {
                RFFLoaderEntry{0, &RFMLoaderV0::load}, RFFLoaderEntry{4, &RFMLoaderV4::load},
                RFFLoaderEntry{6, &RFMLoaderV6::load}, RFFLoaderEntry{8, &RFMLoaderV8::load},
                RFFLoaderEntry{9, &RFMLoaderV9::load}, RFFLoaderEntry{12, &RFMLoaderV12::load}};

        const RFFHeader header = readHeader(in);
        const auto load = findLoader(header.version, OLDER_LOADERS, &RFMLoader::load);

        RFFDynamicMapBinary map = DEFAULT;
        if (!load(in, header, map))
            return DEFAULT;
        return map;
    }

    RFFDynamicMapBinary RFFDynamicMapBinary::readByID(const std::filesystem::path &dir, const uint32_t id) {
        return importFile<RFFDynamicMapBinary>(dir / IOUtilities::fileNameFormat(id, Constants::File::EXT_DYNAMIC_MAP));
    }


    void RFFDynamicMapBinary::exportAsKeyframe(const std::filesystem::path &dir) const {
        exportFile(*this, IOUtilities::generateFilename(dir, Constants::File::EXT_DYNAMIC_MAP, nullptr));
    }

    void RFFDynamicMapBinary::write(std::ofstream &out) const {
        IOUtilities::encodeAndWrite(out, width);
        IOUtilities::encodeAndWrite(out, height);
        IOUtilities::encodeAndWrite(out, logZoom);
        IOUtilities::encodeAndWrite(out, period);
        IOUtilities::encodeAndWrite(out, logMaxIteration);

        const uint32_t levels = hasRawIterations() ? static_cast<uint32_t>(periodMat.levels()) : 0;
        IOUtilities::encodeAndWrite(out, levels);

        PixelDictionary dictionary;
        std::vector arrays = {std::as_bytes(std::span(logIterations))};
        if (levels > 0) {
            dictionary = PixelDictionary::from(iterations, levels, decIterations);
            IOUtilities::encodeAndWrite(out, periodMat.getRaw());
            IOUtilities::encodeAndWrite(out, static_cast<uint64_t>(dictionary.size()));
            arrays.push_back(std::as_bytes(std::span(dictionary.references)));
            for (const std::vector<uint64_t> &column: dictionary.columns) {
                arrays.push_back(std::as_bytes(std::span(column)));
            }
        }

        const auto planes = BytePlaneCodec::encode(arrays, width);
        if (!planes) {
            out.setstate(std::ios::failbit);
            return;
        }
        for (const BytePlaneCodec::Plane &plane: *planes) {
            IOUtilities::encodeAndWrite(out, static_cast<uint64_t>(plane.size()));
            IOUtilities::encodeAndWrite(out, reinterpret_cast<const char *>(plane.data()), plane.size());
        }
    }

} // namespace merutilm::rff2
