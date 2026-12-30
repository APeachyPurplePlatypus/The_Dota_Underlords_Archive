#pragma once
// src: RTTI .?AVCDeferredLightObject@@ (vtable client.dll:0xe1aa68, size 0x150 from the destructor 0x5c55d0),
//      .?AVCDeferredLightObjectDesc@@ (vtable client.dll:0xe1aac0). guess: the member names

#include <string.h>

#include "interfaces/irendercontext.h"
#include "interfaces/irenderdevice.h"
#include "mathlib_vmatrix.h"
#include "scene_object_desc.h"

// The parameters of the light (read by client.dll:0x5c4b90, which fills the shader constants).
struct DeferredLightParams_t {
    float m_flRadius;           // +0x00
    float m_flSpotFoV;          // +0x04 in degrees
    uint32_t m_nUnk08;          // +0x08
    Vector m_vecForward;        // +0x0c
    Vector m_vecLeft;           // +0x18
    Vector m_vecUp;             // +0x24
    float m_flStartFalloff;     // +0x30
    float m_flDistanceFalloff;  // +0x34
    float m_flRotation;         // +0x38 in radians
    uint32_t m_nUnk3C[3];       // +0x3c
    // +0x48 one bit per shader combo. guess: names
    uint32_t m_bUnkBit0 : 1;
    uint32_t m_bComboBit1 : 1;
    uint32_t m_bComboBit2 : 1;
    uint32_t m_bComboBit3 : 1;
    uint32_t m_bUnkBit4 : 1;
    uint32_t m_bComboBit5 : 1;
    uint32_t m_bComboBit6 : 1;
    uint32_t m_nUnkBits : 25;
    uint32_t m_nUnk4C;          // +0x4c
};
static_assert(offsetof(DeferredLightParams_t, m_vecForward) == 0x0c, "Light direction offset");
static_assert(offsetof(DeferredLightParams_t, m_vecLeft) == 0x18, "Light left axis offset");
static_assert(offsetof(DeferredLightParams_t, m_vecUp) == 0x24, "Light up axis offset");
static_assert(sizeof(DeferredLightParams_t) == 0x50, "DeferredLightParams_t size");

struct DeferredLightState_t {
    Vector m_vecOrigin;             // +0x00
    float m_flColor[4];             // +0x0c
    uint32_t m_nUnk1C;              // +0x1c
    DeferredLightParams_t m_Params; // +0x20
    ResourceHandle_t m_hProjectedTexture; // +0x70
    uint64_t m_nUnk78;              // +0x78
};
static_assert(sizeof(DeferredLightState_t) == 0x80, "DeferredLightState_t size");

// What the light shader reads (filled by client.dll:0x5c4b90).
struct DeferredLightConstants_t {
    Vector m_vecOrigin;           // +0x00
    float m_flRadius;             // +0x0c
    float m_flColor[4];           // +0x10
    uint32_t m_nUnk20;            // +0x20
    float m_flSpotRadius;              // +0x24
    float m_flOneMinusStartFalloff;    // +0x28
    float m_flOneMinusDistanceFalloff; // +0x2c
    Vector m_vecForward;          // +0x30
    float m_flCosRotation;        // +0x3c
    float m_flSinRotation;        // +0x40
    uint32_t m_nUnk44[3];         // +0x44 // RULE-EXCEPTION: filler-member, not written by the constructor or the update, role unresolved
    VMatrix m_matWorldToLight;    // +0x50 only for a spot light with a texture
};
static_assert(offsetof(DeferredLightConstants_t, m_flSpotRadius) == 0x24, "Spot radius offset");
static_assert(offsetof(DeferredLightConstants_t, m_vecForward) == 0x30, "Shader direction offset");
static_assert(offsetof(DeferredLightConstants_t, m_matWorldToLight) == 0x50, "World-to-light matrix offset");
static_assert(sizeof(DeferredLightConstants_t) == 0x90, "DeferredLightConstants_t size");

// guess: names. The static combos of the light shader.
enum DeferredLightCombo_t {
    DEFERRED_LIGHT_COMBO_NONE_YET = -1,
    DEFERRED_LIGHT_COMBO_SPOT = 1 << 0,
    DEFERRED_LIGHT_COMBO_TEXTURE = 1 << 1,
};

class CDeferredLightObject : public CSceneObject {
public:
    CDeferredLightObject() {
        memset(&m_Light, 0, sizeof(m_Light));
        m_nShaderCombo = -1;
        m_hConstants = nullptr;
        m_hDynamicConstants = nullptr;
        g_pSceneSystem->SetSceneObjectTypeID(this, g_pSceneSystem->GetSceneObjectTypeID("DeferredLight"));
    }
    ~CDeferredLightObject() override;

    bool UpdateConstants(IRenderContext* pRenderContext); // src: client.dll:0x5c4df0 guess: name
    void FillConstants(const DeferredLightParams_t* pParams, DeferredLightConstants_t* pConstants); // src: client.dll:0x5c4b90 guess: name

    ConstantBufferHandle_t* m_hConstants;        // +0xb0
    ConstantBufferHandle_t* m_hDynamicConstants; // +0xb8
    DeferredLightState_t m_Light;                // +0xc0
    int m_nShaderCombo;                          // +0x140 -1 until the constants were made
};
static_assert(offsetof(CDeferredLightObject, m_hConstants) == 0xb0, "CDeferredLightObject::m_hConstants");
static_assert(offsetof(CDeferredLightObject, m_Light) == 0xc0, "CDeferredLightObject::m_Light");
static_assert(offsetof(CDeferredLightObject, m_Light.m_hProjectedTexture) == 0x130, "CDeferredLightObject::m_hProjectedTexture");
static_assert(offsetof(CDeferredLightObject, m_nShaderCombo) == 0x140, "CDeferredLightObject::m_nShaderCombo");
static_assert(sizeof(CDeferredLightObject) == 0x150, "CDeferredLightObject size");

class CDeferredLightObjectDesc : public ISceneObjectDescBase<CDeferredLightObject> {
public:
    const char* GetName() const override { return "CDeferredLightObjectDesc"; }
    CSceneObject* CreateObject() override; // client.dll:0x5c5680

    void* m_pShaderBinding; // +0x08 what GetStaticShaderBinding(4, 2) returned
};
