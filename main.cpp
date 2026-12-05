#include "cmake-build-debug/_deps/assimp-src/code/AssetLib/Blender/BlenderDNA.h"
#include "src/di/DIContainer.h"
#include "src/renderer/domain/Model.h"
#include "src/FPSCamera.h"
#include "src/Scene.h"
#include "src/GLFWWindowImpl.h"
#include "src/InputController.h"
#include "src/gameObject/Camera.h"
#include "src/gameObject/primitives/Cube.h"
#include "src/components/MeshRenderer.h"
#include "src/components/light/LightFactory.h"
#include "src/components/physics/collision/BoxCollider.h"
#include "src/components/light/PointLight.h"
#include "src/components/light/SpotLight.h"
#include "src/gameObject/primitives/Plane.h"
#include "src/gameObject/primitives/Sphere.h"
#include "src/IO/FileReader.h"
#include "src/renderer/DrawCall.h"
#include <iostream>

class MeshRenderer;
class Camera;
class BoxCollider;

int main() {
    constexpr int width = 2160;
    constexpr int height = 1440;

    DIContainer *container = &DIContainer::GetInstance();

    Rendering::IRenderer *renderer = container->Get<Rendering::IRenderer>();

    AssetManager *assetManager = container->Get<AssetManager>();

    auto pbrShader = assetManager->Import<Shader>("pbr/pbr", {{"renderFace", "Both"}});
    auto phongShader0 = assetManager->Import<Shader>("phong/phong", {{"renderFace", "Both"}, {"fillMode", "wireframe"}});
    auto phongShader = assetManager->Import<Shader>("phong/phong", {{"renderFace", "Both"}});
    auto depthShader = assetManager->Import<Shader>("depth/depth", {{"renderFace", "Front"}, {"isDepthOnly", "true"}});
    auto skyboxShader = assetManager->Import<Shader>("skybox/skybox", {{"renderFace", "Both"}});
    auto reflactionShader = assetManager->Import<Shader>("reflaction/reflaction", {{"renderFace", "Both"}});
    auto refractionShader = assetManager->Import<Shader>("refraction/refraction", {{"renderFace", "Both"}});
    auto envShader = assetManager->Import<Shader>("irradiance/irradiance", {{"renderFace", "Both"}});
    auto prefilterShader = assetManager->Import<Shader>("prefilter/prefilter", {{"renderFace", "Both"}});
    auto brdfShader = assetManager->Import<Shader>("brdf/brdf", {{"renderFace", "Both"}});

    renderer->SetDepthShader(*depthShader);

    auto material0 = new Material(phongShader0, 32);
    auto material1 = new Material(phongShader, 32);
    auto material2 = new Material(phongShader, 32);
    auto material3 = new Material(phongShader, 32);
    auto pbrMaterial = new Material(pbrShader, 512);
    auto weaponMaterial = new Material(pbrShader, 512);
    auto rustedironMaterial = new Material(pbrShader, 512);
    auto rustediron2Material = new Material(pbrShader, 512);
    auto skyboxMaterial = new Material(skyboxShader, 0);
    auto reflactionMaterial = new Material(reflactionShader, 0);
    auto refractionMaterial = new Material(refractionShader, 0);
    auto envMaterial = new Material(envShader, 512, "Env Material");
    auto prefilterMaterial = new Material(prefilterShader, 512, "Prefilter Material");
    auto brdfMaterial = new Material(brdfShader, 512, "BRDF Material");

    renderer->SetSkyboxMaterial(*skyboxMaterial);

    auto *camera = new FPSCamera(60, 0.03, 100,  16.0f / 9.0f);
    camera->GetTransform()->position = Vector3(0, 0, 0);
    camera->GetTransform()->rotation = Quaternion::Identity();
    camera->Start();

    const auto envCube = Cube::BuildCube();
    envCube->GetComponent<MeshRenderer>()->material = envMaterial;
    envCube->GetComponent<Transform>()->position = Vector3(0.0f, 0.0f, 0.0f);

    const auto brdfPlane = Plane::BuildPlane();
    brdfPlane->GetComponent<MeshRenderer>()->material = brdfMaterial;
    brdfPlane->GetComponent<Transform>()->position = Vector3(0.0f, 0.0f, 0.0f);

    //   float angle2 = 0;
    // Quaternion rot = Quaternion::FromEulerAngles(0, angle2, 0);
    // Vector3 dir = Vector3(rot.ToMatrix4x4().GetColumn(2).x, rot.ToMatrix4x4().GetColumn(2).y, rot.ToMatrix4x4().GetColumn(2).z).Normalize();
    //
    // auto eye = Vector3(0, 0, 0);
    // const Matrix4x4 vp = Matrix4x4::Perspective(60, 16.0f / 9.0f, 0.03, 100) * Matrix4x4::LookAt(eye, eye + Vector3::Forward(), Vector3::Up());
    //
    // Matrix4x4 persp = Matrix4x4::Perspective(60, 16.0f / 9.0f, 0.03, 100);
    //
    // std::cout << "matrix: " << persp << std::endl;
    //
    // PlaneM* planes = vp.GetPlanes();
    //
    // Vector3 A = Vector3(-1, -1, 0);
    // Vector3 B = Vector3(1, -1, 0);
    // Vector3 C = Vector3(-1, 1, 0);
    // Vector3 D = Vector3(1, 1, 0);
    //
    // Vector3 E = Vector3(-1, -1, 1);
    // Vector3 F = Vector3(1, -1, 1);
    // Vector3 G = Vector3(-1, 1, 1);
    // Vector3 H = Vector3(1, 1, 1);
    //
    // std::cout << "A: " << (vp.Inverse() * A) << std::endl;
    //
    // A = (vp.Inverse() * A);
    // B = (vp.Inverse() * B);
    // C = (vp.Inverse() * C);
    // D = (vp.Inverse() * D);
    // E = (vp.Inverse() * E);
    // F = (vp.Inverse() * F);
    // G = (vp.Inverse() * G);
    // H = (vp.Inverse() * H);
    //
    // std::vector<Vertex> vertices ;
    //
    // vertices.push_back({ .position = Vector3(A.x, A.y, A.z) });
    // vertices.push_back({ .position = Vector3(B.x, B.y, B.z) });
    // vertices.push_back({ .position = Vector3(C.x, C.y, C.z) });
    // vertices.push_back({ .position = Vector3(D.x, D.y, D.z) });
    //
    // vertices.push_back({ .position = Vector3(E.x, E.y, E.z) });
    // vertices.push_back({ .position = Vector3(F.x, F.y, F.z) });
    // vertices.push_back({ .position = Vector3(G.x, G.y, G.z) });
    // vertices.push_back({ .position = Vector3(H.x, H.y, H.z) });
    //
    // std::vector<uint16_t> indices = {
    //     0, 2, 4, 4, 6, 2,
    //     1, 5, 3, 3, 7, 5,
    //     2, 3, 6, 6, 7, 3,
    //     0, 1, 4, 4, 5, 1
    // };
    //
    // for (auto vertex : vertices) {
    //     std::cout << vertex.position << std::endl;
    // }
    //
    // Mesh* cameraMesh = renderer->CreateMesh(vertices, indices);
    // const std::shared_ptr<Mesh> sharedMesh(cameraMesh);
    // GameObject *cameraGO = new GameObject("Camera");
    // cameraGO->AddComponent<MeshRenderer>();
    // cameraGO->GetComponent<MeshRenderer>()->mesh = sharedMesh;
    // cameraGO->GetComponent<MeshRenderer>()->material = material0;
    // cameraGO->AddComponent<Transform>();
    // cameraGO->GetTransform()->position = Vector3(8, 3, 0);
    // cameraGO->GetTransform()->rotation = Quaternion::Identity();
    // cameraGO->GetTransform()->scale = Vector3(1, 1, 1);

    const auto cube1 = Cube::BuildCube();
    cube1->GetComponent<MeshRenderer>()->material = material1;
    cube1->GetComponent<Transform>()->position = Vector3(1.0f, 4.0f, 3.0f);

    const auto cube2 = Cube::BuildCube();
    cube2->GetComponent<MeshRenderer>()->material = reflactionMaterial;
    cube2->GetComponent<Transform>()->position = Vector3(3, 7.0f, 8.0f);

    const auto cube3 = Cube::BuildCube();
    cube3->GetComponent<MeshRenderer>()->material = refractionMaterial;
    cube3->GetComponent<Transform>()->position = Vector3(7, 4.0f, 8.0f);

    const auto prefilterCube = Cube::BuildCube();
    prefilterCube->GetComponent<MeshRenderer>()->material = prefilterMaterial;
    prefilterCube->GetComponent<Transform>()->position = Vector3(0.0f, 0.0f, 0.0f);

    const auto rustediron = Sphere::BuildSphere();
    rustediron->GetComponent<MeshRenderer>()->material = rustedironMaterial;
    rustediron->GetComponent<Transform>()->position = Vector3(8, 4.0f, 5.0f);

    const auto rustediron2 = Sphere::BuildSphere();
    rustediron2->GetComponent<MeshRenderer>()->material = rustediron2Material;
    rustediron2->GetComponent<Transform>()->position = Vector3(4, 4.0f, 5.0f);

    const auto brickwall = Plane::BuildPlane();
    brickwall->GetComponent<MeshRenderer>()->material = material2;
    brickwall->GetComponent<Transform>()->position = Vector3(20, 7.0f, 0.0f);
    brickwall->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(90.0f, 0.0f, 0.0f);
    brickwall->GetComponent<Transform>()->scale = Vector3(5.0f, 5.0f, 1.0f);

    auto *houseModel = container->Get<AssetManager>()->Import<Model>(
        R"(assets/models/autumn-house/source/House_scene_01.fbx)");
    houseModel->root->GetTransform()->position = Vector3(0, 0, 0);
    houseModel->root->GetTransform()->rotation = Quaternion::Identity();

    auto *backpackModel = container->Get<AssetManager>()->Import<Model>(
        R"(assets/models/Survival_BackPack_2/Survival_BackPack_2.fbx)");

    uint32_t size = backpackModel->root->GetComponentsInChildren<MeshRenderer>().size();

    for (int i = 0; i < size; i++) {
        backpackModel->root->GetComponentsInChildren<MeshRenderer>()[i]->material = pbrMaterial;
    }

    backpackModel->root->GetTransform()->position = Vector3(5, 5, -8);
    backpackModel->root->GetTransform()->rotation = Quaternion::Identity();
    backpackModel->root->GetTransform()->scale = Vector3(0.01, 0.01, 0.01);

    auto *backpackModel2 = container->Get<AssetManager>()->Import<Model>(
        R"(assets/models/Survival_BackPack_2/Survival_BackPack_2.fbx)");

    for (int i = 0; i < size; i++) {
        backpackModel2->root->GetComponentsInChildren<MeshRenderer>()[i]->material = material3;
    }

    backpackModel2->root->GetTransform()->position = Vector3(10, 5, -8);
    backpackModel2->root->GetTransform()->rotation = Quaternion::Identity();
    backpackModel2->root->GetTransform()->scale = Vector3(0.01, 0.01, 0.01);

    auto *weapon = container->Get<AssetManager>()->Import<Model>(R"(assets/models/Cerberus_by_Andrew_Maximov/Cerberus_LP.fbx)");
    weapon->root->GetComponentsInChildren<MeshRenderer>()[0]->material = weaponMaterial;
    weapon->root->GetTransform()->position = Vector3(5, 5, 3);
    weapon->root->GetTransform()->scale = Vector3(0.05, 0.05, 0.05);

    auto *erika = container->Get<AssetManager>()->Import<Model>(R"(assets/models/Erika.fbx)");
    erika->root->GetComponentsInChildren<MeshRenderer>()[0]->material = material1;
    erika->root->GetTransform()->scale = Vector3(0.05, 0.05, 0.05);
    erika->root->GetTransform()->position = Vector3(10, 2, 0);

    TextureAsset *woodDiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/wood_diffuse.png)");

    Rendering::Texture *woodDiffuseTexture = new Rendering::Texture(woodDiffuseTextureAsset->Width,
                                                                    woodDiffuseTextureAsset->Height,
                                                                    woodDiffuseTextureAsset->Data);

    TextureAsset *toyBoxDispTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/toy_box_disp.png)");

    Rendering::Texture *toyBoxDispTexture = new Rendering::Texture(toyBoxDispTextureAsset->Width,
                                                                   toyBoxDispTextureAsset->Height,
                                                                   toyBoxDispTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *toyBoxNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/toy_box_normal.png)");

    Rendering::Texture *toyBoxNormalTexture = new Rendering::Texture(toyBoxNormalTextureAsset->Width,
                                                                     toyBoxNormalTextureAsset->Height,
                                                                     toyBoxNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustedironDiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron/rustediron2_basecolor.png)");

    Rendering::Texture *rustedironDiffuseTexture = new Rendering::Texture(
        rustedironDiffuseTextureAsset->Width, rustedironDiffuseTextureAsset->Height,
        rustedironDiffuseTextureAsset->Data);

    TextureAsset *rustedironMetallicTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron/rustediron2_metallic.png)");

    Rendering::Texture *rustedironMetallicTexture = new Rendering::Texture(
        rustedironMetallicTextureAsset->Width, rustedironMetallicTextureAsset->Height,
        rustedironMetallicTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustedironNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron/rustediron2_normal.png)");

    Rendering::Texture *rustedironNormalTexture = new Rendering::Texture(
        rustedironNormalTextureAsset->Width, rustedironNormalTextureAsset->Height, rustedironNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustedironRoughnessTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron/rustediron2_roughness.png)");

    Rendering::Texture *rustedironRoughnessTexture = new Rendering::Texture(
        rustedironRoughnessTextureAsset->Width, rustedironRoughnessTextureAsset->Height,
        rustedironRoughnessTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustediron2DiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron2/rustediron2_basecolor.png)");

    Rendering::Texture *rustediron2DiffuseTexture = new Rendering::Texture(
        rustediron2DiffuseTextureAsset->Width, rustediron2DiffuseTextureAsset->Height,
        rustediron2DiffuseTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustediron2MetallicTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron2/rustediron2_metallic.png)");

    Rendering::Texture *rustediron2MetallicTexture = new Rendering::Texture(
        rustediron2MetallicTextureAsset->Width, rustediron2MetallicTextureAsset->Height,
        rustediron2MetallicTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustediron2NormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron2/rustediron2_normal.png)");

    Rendering::Texture *rustediron2NormalTexture = new Rendering::Texture(
        rustediron2NormalTextureAsset->Width, rustediron2NormalTextureAsset->Height,
        rustediron2NormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *rustediron2RoughnessTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/rustediron2/rustediron2_roughness.png)");

    Rendering::Texture *rustediron2RoughnessTexture = new Rendering::Texture(
        rustediron2RoughnessTextureAsset->Width, rustediron2RoughnessTextureAsset->Height,
        rustediron2RoughnessTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *backpackDiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/Survival_BackPack_2/1001_albedo.jpg)");

    Rendering::Texture *backpackDiffuseTexture = new Rendering::Texture(backpackDiffuseTextureAsset->Width,
                                                                        backpackDiffuseTextureAsset->Height,
                                                                        backpackDiffuseTextureAsset->Data);

    TextureAsset *backpackSpecularTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/Survival_BackPack_2/1001_metallic.jpg)");

    Rendering::Texture *backpackSpecularTexture = new Rendering::Texture(
        backpackSpecularTextureAsset->Width, backpackSpecularTextureAsset->Height, backpackSpecularTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *backpackRougnessTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/Survival_BackPack_2/1001_roughness.jpg)");

    Rendering::Texture *backpackRougnessTexture = new Rendering::Texture(
        backpackRougnessTextureAsset->Width, backpackRougnessTextureAsset->Height, backpackRougnessTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *backpackAOTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/Survival_BackPack_2/1001_AO.jpg)");

    Rendering::Texture *backpackAOTexture = new Rendering::Texture(backpackAOTextureAsset->Width,
                                                                   backpackAOTextureAsset->Height,
                                                                   backpackAOTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *backpackNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/Survival_BackPack_2/1001_normal.png)");

    Rendering::Texture *backpackNormalTexture = new Rendering::Texture(backpackNormalTextureAsset->Width,
                                                                       backpackNormalTextureAsset->Height,
                                                                       backpackNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *brickwallDiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/brickwall_diffuse.jpg)");

    Rendering::Texture *brickwallDiffuseTexture = new Rendering::Texture(
        brickwallDiffuseTextureAsset->Width, brickwallDiffuseTextureAsset->Height, brickwallDiffuseTextureAsset->Data);

    TextureAsset *brickwallNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/brickwall_normal.jpg)");

    Rendering::Texture *brickwallNormalTexture = new Rendering::Texture(brickwallNormalTextureAsset->Width,
                                                                        brickwallNormalTextureAsset->Height,
                                                                        brickwallNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *brickwallHeightTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/brickwall_height.jpg)");

    Rendering::Texture *brickwallHeightTexture = new Rendering::Texture(brickwallHeightTextureAsset->Width,
                                                                        brickwallHeightTextureAsset->Height,
                                                                        brickwallHeightTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *defaultNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/brickwall/default_normal.jpg)");

    Rendering::Texture *defaultNormalTexture = new Rendering::Texture(defaultNormalTextureAsset->Width,
                                                                      defaultNormalTextureAsset->Height,
                                                                      defaultNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *diffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/glove/texture/wood_with_steel_diffuse.png)");

    Rendering::Texture *diffuseTexture = new Rendering::Texture(diffuseTextureAsset->Width, diffuseTextureAsset->Height,
                                                                diffuseTextureAsset->Data);

    TextureAsset *normalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/glove/texture/wood_with_steel_normal.jpg)");

    Rendering::Texture *normalTexture = new Rendering::Texture(normalTextureAsset->Width, normalTextureAsset->Height,
                                                               normalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *specularTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/glove/texture/wood_with_steel_specular.png)");

    Rendering::Texture *specularTexture = new Rendering::Texture(specularTextureAsset->Width,
                                                                 specularTextureAsset->Height,
                                                                 specularTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *houseTextureAsset1 = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/autumn-house/textures/House_texture_01_00.png)");

    Rendering::Texture *houseTexture1 = new Rendering::Texture(houseTextureAsset1->Width, houseTextureAsset1->Height,
                                                               houseTextureAsset1->Data);

    TextureAsset *houseTextureAsset2 = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/autumn-house/textures/House_texture_02_00.png)");

    Rendering::Texture *houseTexture2 = new Rendering::Texture(houseTextureAsset2->Width, houseTextureAsset2->Height,
                                                               houseTextureAsset2->Data);

    TextureAsset *carTextureAsset1 = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/autumn-house/textures/Car_textures_01_01.png)");

    Rendering::Texture *carTexture1 = new Rendering::Texture(carTextureAsset1->Width, carTextureAsset1->Height,
                                                             carTextureAsset1->Data);

    TextureAsset *plainTextureAsset1 = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/autumn-house/textures/Plain_textures_01_00.png)");

    Rendering::Texture *plainTexture1 = new Rendering::Texture(plainTextureAsset1->Width, plainTextureAsset1->Height,
                                                               plainTextureAsset1->Data);

    TextureAsset *plantsTextureAsset1 = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/models/autumn-house/textures/Plants_textures_01_00.png)");

    Rendering::Texture *plantsTexture1 = new Rendering::Texture(plantsTextureAsset1->Width, plantsTextureAsset1->Height,
                                                                plantsTextureAsset1->Data);

    //skybox
    TextureAsset *skyboxRightTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/right.jpg)");


    TextureAsset *skyboxLeftTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/left.jpg)");

    TextureAsset *skyboxTopTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/top.jpg)");


    TextureAsset *skyboxBottomTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/bottom.jpg)");


    TextureAsset *skyboxFrontTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/front.jpg)");

    TextureAsset *skyboxBackTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
        R"(assets/textures/skybox/back.jpg)");

    std::vector<void *> skyboxTextures = {
        skyboxRightTextureAsset->Data, skyboxLeftTextureAsset->Data, skyboxTopTextureAsset->Data,
        skyboxBottomTextureAsset->Data, skyboxFrontTextureAsset->Data, skyboxBackTextureAsset->Data
    };

    Rendering::Texture *skybox = new Rendering::Texture(
        skyboxBackTextureAsset->Width,
        skyboxBackTextureAsset->Height,
        Rendering::TextureWrap::Clamp,
        Rendering::TextureFilter::Trilinear,
        Rendering::TextureFormat::SRGBA,
        5,
        skyboxTextures);

    TextureAsset *weaponDiffuseTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
    R"(assets/models/Cerberus_by_Andrew_Maximov/Textures/Cerberus_A.tga)");

    Rendering::Texture *weaponDiffuseTexture = new Rendering::Texture(
        weaponDiffuseTextureAsset->Width, weaponDiffuseTextureAsset->Height, weaponDiffuseTextureAsset->Data);

    TextureAsset *weaponMetallicTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
    R"(assets/models/Cerberus_by_Andrew_Maximov/Textures/Cerberus_M.tga)");

    Rendering::Texture *weaponMetallicTexture = new Rendering::Texture(
        weaponMetallicTextureAsset->Width, weaponMetallicTextureAsset->Height, weaponMetallicTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *weaponNormalTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
    R"(assets/models/Cerberus_by_Andrew_Maximov/Textures/Cerberus_N.tga)");

    Rendering::Texture *weaponNormalTexture = new Rendering::Texture(
        weaponNormalTextureAsset->Width, weaponNormalTextureAsset->Height, weaponNormalTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *weaponRoughnessTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
   R"(assets/models/Cerberus_by_Andrew_Maximov/Textures/Cerberus_R.tga)");

    Rendering::Texture *weaponRoughnessTexture = new Rendering::Texture(
        weaponRoughnessTextureAsset->Width, weaponRoughnessTextureAsset->Height, weaponRoughnessTextureAsset->Data, Rendering::TextureFormat::RGBA);

    TextureAsset *weaponAOTextureAsset = container->Get<AssetManager>()->Import<TextureAsset>(
R"(assets/models/Cerberus_by_Andrew_Maximov/Textures/Raw/Cerberus_AO.tga)");

    Rendering::Texture *weaponAOTexture = new Rendering::Texture(
        weaponAOTextureAsset->Width, weaponAOTextureAsset->Height, weaponAOTextureAsset->Data, Rendering::TextureFormat::RGBA);

    weaponMaterial->SetTexture(4, *weaponDiffuseTexture);
    weaponMaterial->SetTexture(5, *weaponNormalTexture);
    weaponMaterial->SetTexture(6, *weaponDiffuseTexture);
    weaponMaterial->SetTexture(7, *weaponMetallicTexture);
    weaponMaterial->SetTexture(8, *weaponRoughnessTexture);
    weaponMaterial->SetTexture(9, *weaponAOTexture);

    weaponMaterial->SetProperty("material.shininess", 32.0f);
    weaponMaterial->SetProperty("material.albedo", Vector3(1.0f, 1.0f, 1.0f));
    weaponMaterial->SetProperty("material.metallic", 1.0f);
    weaponMaterial->SetProperty("material.roughness", 1.0f);
    weaponMaterial->SetProperty("material.ao", 1.0f);

    skyboxMaterial->SetTexture(3, *skybox);
    reflactionMaterial->SetTexture(3, *skybox);
    refractionMaterial->SetTexture(3, *skybox);
    envMaterial->SetTexture(1, *skybox);
    prefilterMaterial->SetTexture(1, *skybox);

    houseModel->materials[0].SetTexture(4, *houseTexture2);
    houseModel->materials[1].SetTexture(4, *houseTexture1);
    houseModel->materials[2].SetTexture(4, *plantsTexture1);
    houseModel->materials[3].SetTexture(4, *carTexture1);
    houseModel->materials[4].SetTexture(4, *plainTexture1);
    houseModel->materials[5].SetTexture(4, *plantsTexture1);

    houseModel->materials[0].SetTexture(7, *defaultNormalTexture);
    houseModel->materials[1].SetTexture(7, *defaultNormalTexture);
    houseModel->materials[2].SetTexture(7, *defaultNormalTexture);
    houseModel->materials[3].SetTexture(7, *defaultNormalTexture);
    houseModel->materials[4].SetTexture(7, *defaultNormalTexture);
    houseModel->materials[5].SetTexture(7, *defaultNormalTexture);

    houseModel->materials[0].SetProperty("material.shininess", 32.0f);
    houseModel->materials[1].SetProperty("material.shininess", 32.0f);
    houseModel->materials[2].SetProperty("material.shininess", 32.0f);
    houseModel->materials[3].SetProperty("material.shininess", 32.0f);
    houseModel->materials[4].SetProperty("material.shininess", 32.0f);
    houseModel->materials[5].SetProperty("material.shininess", 32.0f);

    material0->SetTexture(4, *diffuseTexture);
    material0->SetTexture(5, *specularTexture);
    material0->SetTexture(7, *normalTexture);
    material0->SetProperty("material.shininess", 32.0f);

    material1->SetTexture(4, *diffuseTexture);
    material1->SetTexture(5, *specularTexture);
    material1->SetTexture(7, *normalTexture);
    material1->SetProperty("material.shininess", 32.0f);

    material2->SetTexture(4, *brickwallDiffuseTexture);
    material2->SetTexture(7, *brickwallNormalTexture);
    material2->SetTexture(8, *brickwallHeightTexture);
    material2->SetProperty("material.shininess", 32.0f);

    material3->SetTexture(4, *backpackDiffuseTexture);
    material3->SetTexture(5, *backpackSpecularTexture);
    material3->SetTexture(7, *backpackNormalTexture);
    material3->SetProperty("material.shininess", 32.0f);

    pbrMaterial->SetTexture(4, *rustedironDiffuseTexture);
    pbrMaterial->SetTexture(5, *backpackNormalTexture);
    pbrMaterial->SetTexture(6, *backpackDiffuseTexture);
    pbrMaterial->SetTexture(7, *backpackSpecularTexture);
    pbrMaterial->SetTexture(8, *backpackRougnessTexture);
    pbrMaterial->SetTexture(9, *backpackAOTexture);

    pbrMaterial->SetProperty("material.shininess", 32.0f);
    pbrMaterial->SetProperty("material.albedo", Vector3(1.0f, 1.0f, 1.0f));
    pbrMaterial->SetProperty("material.metallic", 1.0f);
    pbrMaterial->SetProperty("material.roughness", 1.0f);
    pbrMaterial->SetProperty("material.ao", 1.0f);

    rustedironMaterial->SetTexture(4, *rustedironDiffuseTexture);
    rustedironMaterial->SetTexture(5, *rustedironNormalTexture);
    rustedironMaterial->SetTexture(6, *rustedironDiffuseTexture);
    rustedironMaterial->SetTexture(7, *rustedironMetallicTexture);
    rustedironMaterial->SetTexture(8, *rustedironRoughnessTexture);
    rustedironMaterial->SetTexture(9, *backpackAOTexture);

    rustedironMaterial->SetProperty("material.shininess", 32.0f);
    rustedironMaterial->SetProperty("material.albedo", Vector3(1.0f, 1.0f, 1.0f));
    rustedironMaterial->SetProperty("material.metallic", 0.5f);
    rustedironMaterial->SetProperty("material.roughness", 0.3f);
    rustedironMaterial->SetProperty("material.ao", 1.0f);

    rustediron2Material->SetTexture(4, *rustediron2DiffuseTexture);
    rustediron2Material->SetTexture(5, *rustediron2NormalTexture);
    rustediron2Material->SetTexture(6, *rustediron2DiffuseTexture);
    rustediron2Material->SetTexture(7, *rustediron2MetallicTexture);
    rustediron2Material->SetTexture(8, *rustediron2RoughnessTexture);
    rustediron2Material->SetTexture(9, *backpackAOTexture);

    // rustediron2Material->SetProperty("material.shininess", 32.0f);
    // rustediron2Material->SetProperty("material.albedo", Vector3(1.0f, 1.0f, 1.0f));
    // rustediron2Material->SetProperty("material.metallic", 0.5f);
    // rustediron2Material->SetProperty("material.roughness", 0.3f);
    // rustediron2Material->SetProperty("material.ao", 1.0f);

    const auto lightFactory = new LightFactory();

    GameObject *ambientLight = lightFactory->SpawnAmbientLight();
    ambientLight->GetComponent<Light>()->color = Color(1.0f, 1.0f, 1.0f, 1.0f);
    ambientLight->GetComponent<Light>()->intensity = 0.06f;

    GameObject *sun = lightFactory->SpawnDirectionalLight();
    sun->GetComponent<Transform>()->position = Vector3(0, 40.0, 0);
    sun->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(90, 0, 0);
    sun->GetComponent<Light>()->intensity = 2.5f;
    sun->GetComponent<Light>()->castShadow = true;

    GameObject *light = lightFactory->SpawnSpotLight();
    light->GetComponent<Transform>()->position = Vector3(0, 6, -10);
    light->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(90, 0, 0);
    light->GetComponent<SpotLight>()->intensity = 4.0f;
    light->GetComponent<SpotLight>()->SetInnerAngle(3.0f);
    light->GetComponent<SpotLight>()->SetOuterAngle(10.0f);
    light->GetComponent<SpotLight>()->SetRange(10.0f);

    GameObject *light2 = lightFactory->SpawnSpotLight();
    light2->GetComponent<Transform>()->position = Vector3(-1, 6, 10);
    light2->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(90, 0, 0);
    light2->GetComponent<SpotLight>()->intensity = 4.0f;
    light2->GetComponent<SpotLight>()->SetInnerAngle(3.0f);
    light2->GetComponent<SpotLight>()->SetOuterAngle(10.0f);
    light2->GetComponent<SpotLight>()->SetRange(10.0f);

    GameObject *lamp = lightFactory->SpawnPointLight();
    lamp->GetComponent<Transform>()->position = Vector3(0, 2, 0);
    lamp->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(0, 0, 0);
    lamp->GetComponent<PointLight>()->intensity = 4.0f;
    lamp->GetComponent<PointLight>()->SetRange(10.0f);

    GameObject *lamp2 = lightFactory->SpawnPointLight();
    lamp2->GetComponent<Transform>()->position = Vector3(0, 6, -10);
    lamp2->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(0, 0, 0);
    lamp2->GetComponent<PointLight>()->intensity = 4.0f;
    lamp2->GetComponent<PointLight>()->SetRange(10.0f);

    GameObject *lamp3 = lightFactory->SpawnPointLight();
    lamp3->GetComponent<Transform>()->position = Vector3(5, 7, 4);
    lamp3->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(0, 0, 0);
    lamp3->GetComponent<PointLight>()->intensity = 4.0f;
    lamp3->GetComponent<PointLight>()->SetRange(10.0f);

    Rendering::DrawCall draw_call = Rendering::DrawCall{
        ._mesh = envCube->GetComponent<MeshRenderer>()->mesh.get(),
        .material = envCube->GetComponent<MeshRenderer>()->material, .transform = envCube->GetTransform()
    };
    Rendering::DrawCall prefilter_draw_call = Rendering::DrawCall{
        ._mesh = prefilterCube->GetComponent<MeshRenderer>()->mesh.get(),
        .material = prefilterCube->GetComponent<MeshRenderer>()->material, .transform = prefilterCube->GetTransform()
    };
    Rendering::DrawCall brdf_draw_call = Rendering::DrawCall{
        ._mesh = brdfPlane->GetComponent<MeshRenderer>()->mesh.get(),
        .material = brdfPlane->GetComponent<MeshRenderer>()->material, .transform = brdfPlane->GetTransform()
    };

    Rendering::BakeRequest bakeRequest;
    bakeRequest.skyboxMaterial = skyboxMaterial;
    bakeRequest.environmentLighting.irradianceMaterial = envMaterial;
    bakeRequest.environmentLighting.clearColor = Color::White();
    bakeRequest.environmentLighting.resolution = Rect{.x = 0, .y = 0, .width = 512, .height = 512};
    bakeRequest.environmentReflections.prefilterMaterial = prefilterMaterial;
    bakeRequest.environmentReflections.clearColor = Color::White();
    bakeRequest.environmentReflections.resolution = Rect{.x = 0, .y = 0, .width = 512, .height = 512};
    bakeRequest.environmentReflections.brdfMaterial = brdfMaterial;

    Rendering::BakedResult bakedResult = renderer->Bake(bakeRequest);

    pbrMaterial->SetTexture(10, *bakedResult.irradianceCubeMap);
    pbrMaterial->SetTexture(11, *bakedResult.prefilterCubeMap);
    pbrMaterial->SetTexture(12, *bakedResult.brdfTexture);

    rustedironMaterial->SetTexture(10, *bakedResult.irradianceCubeMap);
    rustedironMaterial->SetTexture(11, *bakedResult.prefilterCubeMap);
    rustedironMaterial->SetTexture(12, *bakedResult.brdfTexture);

    rustediron2Material->SetTexture(10, *bakedResult.irradianceCubeMap);
    rustediron2Material->SetTexture(11, *bakedResult.prefilterCubeMap);
    rustediron2Material->SetTexture(12, *bakedResult.brdfTexture);

    weaponMaterial->SetTexture(10, *bakedResult.irradianceCubeMap);
    weaponMaterial->SetTexture(11, *bakedResult.prefilterCubeMap);
    weaponMaterial->SetTexture(12, *bakedResult.brdfTexture);

    auto *scene = new Scene(camera);
    scene->Add(cube1);
    scene->Add(cube2);
    scene->Add(cube3);
    scene->Add(rustediron);
    scene->Add(rustediron2);
    // scene->Add(erika->root);
    scene->Add(houseModel->root);
    scene->Add(backpackModel->root);
    scene->Add(backpackModel2->root);
    scene->Add(brickwall);
    scene->Add(weapon->root);
      // scene->Add(cameraGO);

    scene->Add(ambientLight);
    scene->Add(sun);
    // scene->Add(light);
    // scene->Add(light2);
    // scene->Add(lamp);
    // scene->Add(lamp2);
    // scene->Add(lamp3);

    scene->Init();

    double delta_time = 0;

    const auto controller = DIContainer::GetInstance().Get<InputController>();

    float t = 16;

    float angle = 0;

    while (container->Get<IWindow>()->IsOpen()) {
        controller->Update();
        delta_time = container->Get<IWindow>()->GetDeltaTime();
        camera->Update(delta_time);
        ambientLight->GetComponent<Light>()->Update(delta_time);

        // cameraGO->GetComponent<Transform>()->rotation =  Quaternion::FromEulerAngles(0, angle, 0);
         // cameraGO->GetComponent<Transform>()->position = camera->GetTransform()->position;
         // cameraGO->GetComponent<Transform>()->rotation = camera->GetTransform()->rotation;


        // sun->GetComponent<Transform>()->RotatePitch(delta_time * 30);

        backpackModel->root->GetComponent<Transform>()->rotation =
                backpackModel->root->GetComponent<Transform>()->rotation * Quaternion::FromAxisAngle(
                    Vector3::Up().x, Vector3::Up().y, Vector3::Up().z, 10 * delta_time);
        cube1->GetComponent<Transform>()->rotation = Quaternion::FromAxisAngle(
            cube1->GetComponent<Transform>()->Right().x, cube1->GetComponent<Transform>()->Right().y,
            cube1->GetComponent<Transform>()->Right().z, angle);
        rustediron->GetComponent<Transform>()->rotation = Quaternion::FromAxisAngle(
            rustediron->GetComponent<Transform>()->Up().x, rustediron->GetComponent<Transform>()->Up().y,
            rustediron->GetComponent<Transform>()->Up().z, angle);
        rustediron->GetComponent<Transform>()->rotation = Quaternion::FromEulerAngles(0, angle, 0);
        angle += 30 * delta_time;
        //angle -= .1;

        renderer->BeginFrame(*camera);
        renderer->Render(*scene);
        renderer->EndFrame();

        // std::cout << "Position: " << camera->GetComponent<Transform>()->position << std::endl;
    }

    return 0;
}
