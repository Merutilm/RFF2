//
// Created by Claude Opus 5.6 on 2026-12-26.
//

#include "CPCLightRays.hpp"

#include "SharedImageContextIndices.hpp"
#include "desc/SharedDescriptorTemplate.hpp"
#include "vulkan-helper/engine/repo/GlobalSamplerRepo.hpp"
#include "vulkan-helper/util/BarrierUtils.hpp"

namespace merutilm::rff2 {
    void CPCLightRays::updateQueue(vkh::DescriptorUpdateQueue &queue, const uint32_t frameIndex) {
        // no operation
    }

    void CPCLightRays::cmdLightRays(const uint32_t frameIndex) {
        const VkCommandBuffer cbh = wc.getCommandBufferGroup().getCommandBuffer(frameIndex).getCommandBufferHandle();
        const auto &dst = getDescriptor(SET_LIGHT_RAYS_IMAGE)
                                  .get<vkh::StorageImage>(0, BINDING_LIGHT_RAYS_DST)
                                  .getImageContextMF()[frameIndex];

        vkh::BarrierUtils::cmdImageMemoryBarrier(cbh, dst.image, 0, VK_ACCESS_SHADER_WRITE_BIT,
                                                 VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL,
                                                 VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                                                 VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT);
        cmdRender(cbh, frameIndex, {});
    }

    void CPCLightRays::pipelineInitialized() {
        // no operation
    }

    void CPCLightRays::renderContextRefreshed() {
        using namespace SharedImageContextIndices;
        auto &sic = wc.getSharedImageContext();
        const auto &src = sic.getImageContextMF(MF_MAIN_RENDER_IMAGE_SECONDARY);
        const auto &dst = sic.getImageContextMF(MF_MAIN_RENDER_DOWNSAMPLED_IMAGE_LIGHT_RAYS);

        setExtent(dst[0].extent);
        auto &desc = getDescriptor(SET_LIGHT_RAYS_IMAGE);
        desc.get<vkh::CombinedImageSampler>(0, BINDING_LIGHT_RAYS_SRC).setImageContextMF(src);
        desc.get<vkh::StorageImage>(0, BINDING_LIGHT_RAYS_DST).setImageContextMF(dst);

        writeDescriptorMF([&desc](vkh::DescriptorUpdateQueue &queue, const uint32_t frameIndex) {
            desc.queue(queue, frameIndex, {}, {BINDING_LIGHT_RAYS_SRC, BINDING_LIGHT_RAYS_DST});
        });
    }

    void CPCLightRays::configurePushConstant(vkh::PipelineLayoutManager &pipelineLayoutManager) {
        // no operation
    }

    void CPCLightRays::configureDescriptors(std::vector<vkh::Descriptor *> &descriptors) {
        using namespace SharedDescriptorTemplate;

        vkh::Sampler &sampler = pickFromGlobalRepository<vkh::GlobalSamplerRepo, vkh::Sampler &>(VkSamplerCreateInfo{
                .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .magFilter = VK_FILTER_LINEAR,
                .minFilter = VK_FILTER_LINEAR,
                .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
                .addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                .addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                .addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                .mipLodBias = 0,
                .anisotropyEnable = VK_FALSE,
                .maxAnisotropy = 0,
                .compareEnable = VK_FALSE,
                .compareOp = VK_COMPARE_OP_ALWAYS,
                .minLod = 0,
                .maxLod = 0,
                .borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK,
                .unnormalizedCoordinates = VK_FALSE,
        });
        auto descManager = vkh::DescriptorManager();
        descManager.appendCombinedImgSampler(BINDING_LIGHT_RAYS_SRC, VK_SHADER_STAGE_COMPUTE_BIT,
                                             std::make_unique<vkh::CombinedImageSampler>(wc.core, sampler, true));
        descManager.appendStorageImage(BINDING_LIGHT_RAYS_DST, VK_SHADER_STAGE_COMPUTE_BIT,
                                       std::make_unique<vkh::StorageImage>(wc.core, true));

        appendUniqueDescriptor(SET_LIGHT_RAYS_IMAGE, descriptors, std::move(descManager));
        appendDescriptor<DescLightRays>(SET_LIGHT_RAYS, descriptors);
    }
} // namespace merutilm::rff2
