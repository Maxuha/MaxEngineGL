//
// Created by zykov on 7/19/2026.
//

#ifndef MAXENGINE_OGLVERTEXBUFFERMANAGER_H
#define MAXENGINE_OGLVERTEXBUFFERMANAGER_H
#include "../domain/buffer/BufferUsage.h"

namespace Rendering {
    struct BufferDesc;

    struct OGLBuffer {
        GLuint glId = 0;
        GLenum type = GL_NONE;

        OGLBuffer() = default;

        OGLBuffer(const OGLBuffer&) = delete;
        OGLBuffer& operator=(const OGLBuffer&) = delete;

        OGLBuffer(OGLBuffer&& other) noexcept : glId(other.glId), type(other.type) {
            other.glId = 0;
            other.type = GL_NONE;
        }

        OGLBuffer& operator=(OGLBuffer&& other) noexcept {
            if (this != &other) {
                if (glId) glDeleteBuffers(1, &glId);
                glId = other.glId;
                type = other.type;
                other.glId = 0;
                other.type = GL_NONE;
            }
            return *this;
        }

        ~OGLBuffer() {
            if (glId != 0) {
                glDeleteBuffers(1, &glId);
            }
        }
    };

    class OGLVertexBufferManager {
    public:
        ~OGLVertexBufferManager();

        BufferHandle CreateBuffer(const BufferDesc &desc);

        void UpdateBuffer(BufferHandle handle, const void *data, size_t offset, size_t size);

        OGLBuffer& GetBuffer(BufferHandle handle);

    private:
        std::vector<OGLBuffer> buffers;

        constexpr GLenum MapGLBufferTarget(const BufferUsage usage) {
            switch (usage) {
                case BufferUsage::Vertex:  return GL_ARRAY_BUFFER;
                case BufferUsage::Index:   return GL_ELEMENT_ARRAY_BUFFER;
                case BufferUsage::Uniform: return GL_UNIFORM_BUFFER;
                case BufferUsage::Storage: return GL_SHADER_STORAGE_BUFFER;
            }
            assert(false && "Unknown BufferUsage");
        }
    };
} // Rendering

#endif //MAXENGINE_OGLVERTEXBUFFERMANAGER_H
