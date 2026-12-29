#pragma once

#include "mathlib/camera.h"

class CSceneLayer;

// src: guess - first field initialized to 1 in libscenesystem.dylib:0x109090.
struct SceneViewParameters_t {
    int32_t count;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
};

// src: RTTI ISceneView, libscenesystem.dylib:0x109090 constructs three CFrustum members.
// src: guess - client.dll:0x75e305 and 0x75e2d5 reference the first two frustums.
class ISceneView {
public:
    virtual ~ISceneView();
    virtual CSceneLayer* AddLayer(const char* pszName, const void* pDesc, const uint32_t* pLayerType, void* pUnused) = 0;

    alignas(16) CFrustum m_Frustums[3];
    SceneViewParameters_t m_View;
};
static_assert(offsetof(ISceneView, m_Frustums) == 0x10, "ISceneView frustums");
static_assert(offsetof(ISceneView, m_View) == 0xa60, "ISceneView parameters");
static_assert(offsetof(SceneViewParameters_t, width) == 0xc, "client.dll:0x75c82f");
static_assert(offsetof(SceneViewParameters_t, height) == 0x10, "client.dll:0x75c83a");
