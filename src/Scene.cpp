//
// Created by zykov on 3/17/2026.
//

#include "Scene.h"


#include "renderer/domain/LightItemRenderData.h"

using namespace Rendering;

class AssetManager;

void Scene::Init() const {
    for (GameObject *obj: gameObjects) {
        obj->Start();
    }
}

void Scene::Update(const double delta_time) {
}

void Scene::Add(GameObject *gameObject) {
    gameObjects.push_back(gameObject);
}

std::vector<MeshRenderer *> Scene::GetRenderableMeshes() {
    std::vector<MeshRenderer *> renderable_meshes;
    renderable_meshes.reserve(gameObjects.size());
    for (const auto game_object : gameObjects) {
        if (auto mesh_renderer = game_object->GetComponent<MeshRenderer>()) {
            renderable_meshes.push_back(mesh_renderer);
        }
    }
    return renderable_meshes;
}

std::vector<DrawCall> Scene::GetDrawCalls(const Matrix4x4 &mat) {
    const std::vector<MeshRenderer *> renderers = GetComponents<MeshRenderer>();
    std::vector<DrawCall> drawCalls;
    drawCalls.reserve(renderers.size());

    const auto planes = mat.GetPlanes();

    for (const auto renderer : renderers) {
        Mesh* mesh = renderer->mesh.get();

        if (renderer != nullptr && mesh != nullptr && renderer->material != nullptr) {
            bool isCulled = false;

            Matrix4x4 model = renderer->GetGameObject()->GetTransform()->GetWorldMatrix();
            Vector3 localCenter = mesh->aabb.center;
            Vector3 localExtents = mesh->aabb.extents;

            Vector3 worldCenter = model * localCenter;

            Vector3 worldExtents(
                std::abs(model.m[0][0]) * localExtents.x + std::abs(model.m[0][1]) * localExtents.y + std::abs(model.m[0][2]) * localExtents.z,
                std::abs(model.m[1][0]) * localExtents.x + std::abs(model.m[1][1]) * localExtents.y + std::abs(model.m[1][2]) * localExtents.z,
                std::abs(model.m[2][0]) * localExtents.x + std::abs(model.m[2][1]) * localExtents.y + std::abs(model.m[2][2]) * localExtents.z
            );

            Vector3 worldMin = worldCenter - worldExtents;
            Vector3 worldMax = worldCenter + worldExtents;

            for (int i = 0; i < 6; i++) {
                Vector3 pVertex;
                pVertex.x = planes[i].normal.x >= 0 ? worldMax.x : worldMin.x;
                pVertex.y = planes[i].normal.y >= 0 ? worldMax.y : worldMin.y;
                pVertex.z = planes[i].normal.z >= 0 ? worldMax.z : worldMin.z;

                if (Vector3::DotProduct(planes[i].normal, pVertex) + planes[i].distance < 0) {
                    isCulled = true;
                    break;
                }
            }

            if (!isCulled) {
                drawCalls.push_back(DrawCall { ._mesh = mesh, .material = renderer->material , .transform = renderer->GetGameObject()->GetTransform()});
            }
        }
    }

    return drawCalls;
}

std::vector<Light *> Scene::GetLights() {
    const std::vector<Light *> lights = GetComponents<Light>();
    Light light;

    return lights;
}
