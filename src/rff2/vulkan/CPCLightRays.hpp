//
// Created by Claude Opus 5.6 on 2026-12-26.
//

#pragma once
#include "vulkan-helper/engine/configurator/ComputePipelineConfigurator.hpp"

namespace merutilm::rff2 {
    /** Spreads the bright colors of the image before the bloom from the center. */
    struct CPCLightRays final : public vkh::ComputePipelineConfigurator {
        static constexpr uint32_t SET_LIGHT_RAYS_IMAGE = 0;
        static constexpr uint32_t BINDING_LIGHT_RAYS_SRC = 0;
        static constexpr uint32_t BINDING_LIGHT_RAYS_DST = 1;

        static constexpr uint32_t SET_LIGHT_RAYS = 1;

        explicit CPCLightRays(vkh::Engine &engine, vkh::WindowContext &wc) :
            ComputePipelineConfigurator(engine, wc, "vk_light_rays.comp") {}

        ~CPCLightRays() override = default;

        CPCLightRays(const CPCLightRays &) = delete;

        CPCLightRays &operator=(const CPCLightRays &) = delete;

        CPCLightRays(CPCLightRays &&) = delete;

        CPCLightRays &operator=(CPCLightRays &&) = delete;

        void updateQueue(vkh::DescriptorUpdateQueue &queue, uint32_t frameIndex) override;

        /**
         * It reads the image before the threshold of the bloom, so the image must be readable in the compute shader.
         */
        void cmdLightRays(uint32_t frameIndex);

        void pipelineInitialized() override;

        void renderContextRefreshed() override;

    protected:
        void configurePushConstant(vkh::PipelineLayoutManager &pipelineLayoutManager) override;

        void configureDescriptors(std::vector<vkh::Descriptor *> &descriptors) override;
    };
} // namespace merutilm::rff2
