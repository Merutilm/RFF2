//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#include "RFLLoader.hpp"

namespace merutilm::rff2 {
    void RFLLoader::load(std::ifstream &in, const RFFHeader &, RFFLocationBinary &location) {
        readZoom(in, location);
        readMaxIteration(in, location);
        readCenter(in, location);
        readPeriods(in, location);
    }

    void RFLLoader::readZoom(std::ifstream &in, RFFLocationBinary &location) {
        IOUtilities::readAndDecode(in, &location.logZoom);
    }

    void RFLLoader::readMaxIteration(std::ifstream &in, RFFLocationBinary &location) {
        IOUtilities::readAndDecode(in, &location.logMaxIteration);
    }

    void RFLLoader::readCenter(std::ifstream &in, RFFLocationBinary &location) {
        location.real = readString(in);
        location.imag = readString(in);
    }

    void RFLLoader::readPeriods(std::ifstream &in, RFFLocationBinary &location) {
        uint64_t levels;
        IOUtilities::readAndDecode(in, &levels);
        std::vector<itt::ref> raw(HNREPeriodMat::offset(levels));
        IOUtilities::readAndDecode(in, &raw);
        IOUtilities::readAndDecode(in, &location.hnreInterferenceTolerancePower);
        location.hnrePeriodRequests = HNREPeriodMat(std::move(raw), levels);
    }

    std::string RFLLoader::readString(std::ifstream &in) {
        uint64_t len;
        IOUtilities::readAndDecode(in, &len);

        // the last character is always null
        std::vector<char> characters(len + 1);
        IOUtilities::readAndDecode(in, len, characters.data());
        return characters.data();
    }
} // namespace merutilm::rff2
