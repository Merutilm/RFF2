//
// Created by Claude Opus 5.6 on 2026-12-26.
//

#pragma once
#include <glm/glm.hpp>

namespace merutilm::rff2 {
    /** The bright colors are spread from the center. The default value is not visible. */
    struct ShdLightRaysSettings {

        // the darker colors are not spread
        float threshold = 0.5f;
        float intensity = 0;

        // the ratio to the distance between the pixel and the center
        float length = 0.5f;

        // how much the light remains for each sample
        float decay = 0.95f;
        glm::vec2 center = {0.5f, 0.5f};
    };
} // namespace merutilm::rff2
