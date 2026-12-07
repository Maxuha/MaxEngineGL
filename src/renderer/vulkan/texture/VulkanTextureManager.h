//
// Created by zykov on 6/21/2026.
//

#ifndef MAXENGINE_TEXTUREMANAGER_H
#define MAXENGINE_TEXTUREMANAGER_H
#include <vulkan/vulkan_core.h>

#include "../../ITextureManager.h"
#include "../commandbuffer/VulkanCommandBufferManager.h"
#include "../vertexbuffer/VulkanStagingBufferPool.h"

namespace Rendering {
    struct VulkanTexture {
        VkImage Image;
        std::vector<VkImageView> ImageView;
        VkDeviceMemory DeviceMemory;
        VkSampler Sampler;
        uint32_t Width;
        uint32_t Height;
        uint32_t MipLevels;
        VkFormat Format;
        TextureType Type;
    };

    class VulkanTextureManager {
    public:
        explicit VulkanTextureManager(VulkanLogicalDevice& device, VulkanStagingBufferPool& stagingBufferPool, VulkanCommandBufferManager& commandBufferManager);

        ~VulkanTextureManager();

        TextureHandle CreateTexture(const TextureCreateRequest &request);

        VulkanTexture& GetTexture(TextureHandle texture);

        void UploadData(VkCommandBuffer cmd, TextureHandle handle, const void *data, size_t size);

        void UploadData(VkCommandBuffer cmd, const StagingAllocation &buffer, TextureHandle handle, const std::vector<void *>& data, size_t size, uint32_t layerCount = 1);

    private:
        VulkanLogicalDevice& device;
        VulkanStagingBufferPool& stagingBufferPool;
        VulkanCommandBufferManager& commandBufferManager;

        std::vector<VulkanTexture> textures;

        VkImageView CreateImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags, TextureType type) const;
        void CopyBufferToImage(VkCommandBuffer cmd, VkBuffer buffer, VkDeviceSize offset, VkImage image, uint32_t width, uint32_t height, uint32_t layer = 0) ;
        void TransitionImageLayout(VkCommandBuffer cmd, VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout);

        constexpr VkFormat MapTextureFormat(TextureFormat format) const;
        constexpr VkImageAspectFlags MapImageAspectFlags(TextureFormat format) const;
        constexpr VkImageUsageFlags MapImageUsageFlags(TextureFormat format) const;
    };
} // Rendering

#endif //MAXENGINE_TEXTUREMANAGER_H
