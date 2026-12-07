//
// Created by zykov on 8/8/2026.
//

#ifndef MAXENGINE_OGLDESCRIPTORSETMANAGER_H
#define MAXENGINE_OGLDESCRIPTORSETMANAGER_H
#include "CommandBuffer.h"
#include "../IResourceSetManager.h"
#include "model/OGLPipelineLayout.h"

namespace Rendering {
    struct DescriptorLayout;
    struct DescriptorPoolHandle;

    class OGLResourceItem {
        std::optional<BufferHandle> bufferHandle;
        std::optional<TextureHandle> textureHandle;
        uint32_t binding = 0;

    public:
        void SetBuffer(BufferHandle bufferHandle, uint32_t binding) {
            this->bufferHandle = bufferHandle;
            this->binding = binding;
        }

        void SetTexture(TextureHandle textureHandle, uint32_t binding) {
            this->textureHandle = textureHandle;
            this->binding = binding;
        }

        void SetBinding(uint32_t binding) {
            this->binding = binding;
        }

        BufferHandle GetBufferHandle() const {
            return bufferHandle.value();
        }

        TextureHandle GetTextureHandle() const {
            return textureHandle.value();
        }

        uint32_t GetBinding() const {
            return binding;
        }

        bool IsBuffer() const {
            return bufferHandle.has_value();
        }

        bool isValid() const {
            return bufferHandle.has_value() || textureHandle.has_value();
        }
    };

    struct OGLResourceSet {
        std::vector<OGLResourceItem> items;
    };

    class OGLDescriptorSetManager : public IResourceSetManager {
    public:
        explicit OGLDescriptorSetManager();

        ~OGLDescriptorSetManager() override;

        ResourceSetHandle CreateDescriptorSet(const OGLDescriptorSetLayout &layout);

        ResourceSetLayoutHandle CreateDescriptorSetLayout(const OGLDescriptorSetLayout &layout);

        void BindBuffer(ResourceSetHandle setHandle, uint32_t slot, BufferHandle bufferHandle) override;

        void BindTexture(ResourceSetHandle setHandle, uint32_t slot, TextureHandle textureHandle) override;

        OGLResourceSet &GetResourceSet(ResourceSetHandle setHandle);

        OGLDescriptorSetLayout &GetDescriptorSetLayout(ResourceSetLayoutHandle layoutHandle);

    private:
        std::vector<OGLResourceSet> resourceSets;
        std::vector<OGLDescriptorSetLayout> layouts;
    };
} // Rendering

#endif //MAXENGINE_OGLDESCRIPTORSETMANAGER_H
