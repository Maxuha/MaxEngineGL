//
// Created by zykov on 8/8/2026.
//

#include "OGLDescriptorSetManager.h"

namespace Rendering {
    OGLDescriptorSetManager::OGLDescriptorSetManager() {
    }

    OGLDescriptorSetManager::~OGLDescriptorSetManager() {
    }

    ResourceSetHandle OGLDescriptorSetManager::CreateDescriptorSet(const OGLDescriptorSetLayout &layout) {
        const auto setHandle = ResourceSetHandle{.id = resourceSets.size()};
        OGLResourceSet resourceSet;
        resourceSet.items.resize(layout.bindings.size());
        for (int i = 0; i < layout.bindings.size(); i++) {
            resourceSet.items[i].SetBinding(layout.bindings[i].binding_slot);
        }
        resourceSets.push_back(resourceSet);
        return setHandle;
    }

    ResourceSetLayoutHandle OGLDescriptorSetManager::CreateDescriptorSetLayout(const OGLDescriptorSetLayout &layout) {
        layouts.push_back(layout);
        return ResourceSetLayoutHandle{.Id = layouts.size() - 1};
    }

    void OGLDescriptorSetManager::BindBuffer(const ResourceSetHandle setHandle, const uint32_t slot,
                                             const BufferHandle bufferHandle) {
        OGLResourceSet &resourceSet = resourceSets[setHandle.id];
        const auto item =
                std::ranges::find_if(resourceSet.items, [&](const OGLResourceItem &item) {
                    return item.GetBinding() == slot;
                });

        if (item == resourceSet.items.end()) {
            return;
        }

        item->SetBuffer(bufferHandle, slot);
    }

    void OGLDescriptorSetManager::BindTexture(const ResourceSetHandle setHandle, const uint32_t slot,
                                              const TextureHandle textureHandle) {
        OGLResourceSet &resourceSet = resourceSets[setHandle.id];
        const auto item = std::ranges::find_if(resourceSet.items, [&](const OGLResourceItem &item) {
            return item.GetBinding() == slot;
        });

        if (item == resourceSet.items.end()) {
            return;
        }

        item->SetTexture(textureHandle, slot);
    }

    OGLResourceSet &OGLDescriptorSetManager::GetResourceSet(const ResourceSetHandle setHandle) {
        return resourceSets[setHandle.id];
    }

    OGLDescriptorSetLayout &
    OGLDescriptorSetManager::GetDescriptorSetLayout(const ResourceSetLayoutHandle layoutHandle) {
        return layouts[layoutHandle.Id];
    }
} // Rendering
