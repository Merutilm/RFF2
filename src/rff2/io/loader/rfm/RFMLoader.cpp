//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#include "RFMLoader.hpp"

#include <algorithm>
#include <span>

#include "../../../parallel/ParallelRange.hpp"
#include "../../BytePlaneCodec.hpp"
#include "../../PixelDictionary.hpp"

namespace merutilm::rff2 {
    bool RFMLoader::load(std::ifstream &in, const RFFHeader &, RFFDynamicMapBinary &map) {
        readSize(in, map);
        readIterationInfo(in, map);
        return readPixels(in, map);
    }

    void RFMLoader::readSize(std::ifstream &in, RFFDynamicMapBinary &map) {
        IOUtilities::readAndDecode(in, &map.width);
        IOUtilities::readAndDecode(in, &map.height);
        IOUtilities::readAndDecode(in, &map.logZoom);
    }

    void RFMLoader::readIterationInfo(std::ifstream &in, RFFDynamicMapBinary &map) {
        IOUtilities::readAndDecode(in, &map.period);
        IOUtilities::readAndDecode(in, &map.logMaxIteration);
    }

    bool RFMLoader::readPixels(std::ifstream &in, RFFDynamicMapBinary &map) {
        const size_t len = static_cast<size_t>(map.width) * map.height;
        uint32_t levels = 0;
        uint64_t distinctPixels = 0;
        IOUtilities::readAndDecode(in, &levels);
        if (!in.good() || levels > MAX_LEVELS)
            return false;

        std::vector<itt::ref> rawMat(HNREPeriodMat::offset(levels));
        if (levels > 0) {
            IOUtilities::readAndDecode(in, &rawMat);
            IOUtilities::readAndDecode(in, &distinctPixels);
        }
        if (!in.good() || distinctPixels > len)
            return false;

        const auto position = in.tellg();
        in.seekg(0, std::ios::end);
        auto remained = static_cast<uint64_t>(in.tellg() - position);
        in.seekg(position);

        // log-iterations, references, the iterations of each level, and the decimal
        std::vector<BytePlaneCodec::Plane> planes((levels > 0 ? levels + 3 : 1) * BytePlaneCodec::PLANES_PER_ARRAY);
        for (BytePlaneCodec::Plane &plane: planes) {
            uint64_t size = 0;
            IOUtilities::readAndDecode(in, &size);
            if (!in.good() || size > remained)
                return false;
            plane.resize(size);
            IOUtilities::readAndDecode(in, size, reinterpret_cast<char *>(plane.data()));
            remained -= size;
        }
        const size_t imagePlanes = std::min(planes.size(), 2 * BytePlaneCodec::PLANES_PER_ARRAY);
        if (!in.good() || !BytePlaneCodec::isSizeMatched(std::span(planes).first(imagePlanes), len, map.width))
            return false;

        map.logIterations = ParallelRange::createArray<double>(len);
        PixelDictionary dictionary;
        std::vector arrays = {std::as_writable_bytes(std::span(map.logIterations))};
        if (levels > 0) {
            dictionary.references = ParallelRange::createArray<uint64_t>(len);
            dictionary.columns.resize(levels + 1);
            arrays.push_back(std::as_writable_bytes(std::span(dictionary.references)));
            for (std::vector<uint64_t> &column: dictionary.columns) {
                column = ParallelRange::createArray<uint64_t>(distinctPixels);
                arrays.push_back(std::as_writable_bytes(std::span(column)));
            }
        }
        if (!BytePlaneCodec::decode(planes, arrays, map.width))
            return false;
        if (levels == 0)
            return true;

        map.iterations = ParallelRange::createArray<itt::ptb>(len * levels);
        map.decIterations = ParallelRange::createArray<double>(len);
        map.periodMat = HNREPeriodMat(std::move(rawMat), levels);
        return dictionary.restore(map.iterations, map.decIterations);
    }
} // namespace merutilm::rff2
