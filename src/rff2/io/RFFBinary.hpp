//
// Created by Merutilm on 2025-06-23.
// Modified by Claude Opus 5.6 on 2026-12-26.
//

#pragma once

#include "../app/IOUtilities.h"
#include <algorithm>
#include <array>
#include <concepts>
#include <fstream>

#include "vulkan-helper/base/vkh.hpp"

namespace merutilm::rff2 {

    template <typename T> concept
    RFFBinaryRequirements = requires (const T &a, std::ofstream &out, std::ifstream &in)
    {
        {T::DEFAULT} -> std::same_as<const T&>;
        {a.write(out)} -> std::same_as<void>;
        {T::read(in)} -> std::same_as<T>;

    };

    struct RFFHeader {
        uint32_t version;

        // The first 4 bytes of the file. The version 0 has no version number, so it is a part of the data.
        uint32_t raw;
    };

    /** The loader of the older format. */
    template<typename Load>
    struct RFFLoaderEntry {
        // the last version which uses the format
        uint32_t version;
        Load load;
    };

    struct RFFBinary {

        static constexpr uint32_t VERSION = 20;

        static RFFHeader readHeader(std::ifstream &in) {

            uint32_t version;
            IOUtilities::readAndDecode(in, &version);

            //normalized minimum float bits (approximately 1e-308), version 0.
            return {version > 1u << 23u ? 0 : version, version};
        }

        /**
         * @param olderLoaders the loaders of the older formats, in ascending order of the version
         * @param load the loader of the current format
         * @return the loader which can read the version
         */
        template<typename Load, size_t N>
        static Load findLoader(const uint32_t version, const std::array<RFFLoaderEntry<Load>, N> &olderLoaders,
                               const Load load) {
            const auto found = std::ranges::find_if(
                    olderLoaders, [version](const RFFLoaderEntry<Load> &entry) { return version <= entry.version; });
            return found == olderLoaders.end() ? load : found->load;
        }

        template<RFFBinaryRequirements B>
        static B importFile(const std::filesystem::path &path) {
            if (!std::filesystem::exists(path)) {
                return B::DEFAULT;
            }
            std::ifstream in(path, std::ios::in | std::ios::binary);

            if (!in.is_open()) {
                return B::DEFAULT;
            }
            B result = B::read(in);
            in.close();
            return result;
        }


        template<RFFBinaryRequirements B>
        static void exportFile(const B &b, const std::filesystem::path &path) {
            if (std::ofstream out(path, std::ios::out | std::ios::binary | std::ios::trunc); out.is_open()) {
                IOUtilities::encodeAndWrite(out, VERSION);
                b.write(out);
                out.close();
                if (!out.good())
                    vkh::logger::log_err("ERROR : Cannot write file, {}", path.string());
            } else {
                vkh::logger::log_err("ERROR : Cannot save file");
            }
        }

    };
}
