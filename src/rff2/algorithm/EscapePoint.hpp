//
// Created by Claude Opus 5.6 on 2026-12-27.
//

#pragma once
#include <bit>
#include <glm/glm.hpp>

#include "../calc/complex.hpp"
#include "../calc/iteration_types.hpp"

namespace merutilm::rff2 {

    /** Pixel -> C of the highest level. C = center + scale * (pixel - center of the screen), as the complex numbers. */
    struct EscapeTransform {
        glm::vec2 center = {};
        glm::vec2 scale = {};

        // 0 if the escape points are not stored
        float bailout = 0;

        [[nodiscard]] bool isAvailable() const { return bailout != 0; }
    };

    /**
     * z of the highest level, when |z| exceeds the bailout for the first time.
     * It is stored as the bits of two floats, and it is zero if it does not exist.
     */
    struct EscapePoint {
        // the strands are not visible if it is farther than this
        static constexpr double MAX_DISTANCE2 = 1e36;

        // the lower bits of each float are replaced to the iteration
        static constexpr uint32_t ITERATION_BITS = 3;
        static constexpr uint32_t ITERATION_MASK = (1u << ITERATION_BITS) - 1;

        /**
         * Same as encode_escape_point() of the shader.
         * @param z it must be greater than the bailout, and its square must be smaller than MAX_DISTANCE2
         * @param iteration iteration of the highest level, only the remainder of 64 is stored
         */
        [[nodiscard]] static glm::uvec2 encode(const complex<double> &z, const itt::ptb iteration) {
            const auto replaceBits = [](const double value, const uint32_t bits) {
                return (std::bit_cast<uint32_t>(static_cast<float>(value)) & ~ITERATION_MASK) | (bits & ITERATION_MASK);
            };
            const auto bits = static_cast<uint32_t>(iteration);
            return {replaceBits(z.re, bits), replaceBits(z.im, bits >> ITERATION_BITS)};
        }

        [[nodiscard]] static bool isAvailable(const glm::uvec2 &point) { return point != glm::uvec2(0); }
    };
} // namespace merutilm::rff2
