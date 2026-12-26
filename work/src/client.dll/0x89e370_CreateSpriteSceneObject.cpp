// src: str "env_sprite" (name of the object type at client.dll:0x10bf970); callers client.dll:0x89e956 (C_Sprite) and 0x89f001
// guess: the names of the function and the constants
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/interfaces/imaterial2.h"
#include "../../include/source2/scene_object.h"

extern CSceneObjectType g_SpriteSceneObjectType; // src: client.dll:0x10bf970

constexpr int RENDER_PRIM_TRIANGLES = 5; // public Source 2 name

// client.dll:0x89e370 (368 B): a quad of 200 units, and the size of the texture of its material
CSceneObject* CreateSpriteSceneObject(ISceneWorld* pWorld, const HMaterial& hMaterial, int* pTextureWidth, int* pTextureHeight) {
    GetMaterialData(hMaterial)->GetRepresentativeTextureSize(pTextureWidth, pTextureHeight, 1, 1, true);
    CSceneObject* pObject = g_pSceneSystem->CreateMeshSceneObject(
        pWorld, g_pSceneSystem->GetStaticVertexBinding(0), g_pSceneSystem->GetStaticIndexBinding(0), hMaterial, 4, 6,
        Vector(-100.0f, -100.0f, -100.0f), Vector(100.0f, 100.0f, 100.0f), RENDER_PRIM_TRIANGLES, nullptr, false);
    g_pSceneSystem->SetSceneObjectTypeID(pObject, g_SpriteSceneObjectType.GetID());
    return pObject;
}
