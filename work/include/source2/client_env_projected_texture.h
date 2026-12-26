#pragma once
// src: RTTI (.?AVC_EnvProjectedTexture@@, .?AVC_ModelPointEntity@@, .?AVCProjectedTextureBase@@ in client.dll)
//      schema (work/schemas/client.dll.json C_ModelPointEntity sizeof 1768, CProjectedTextureBase sizeof 488, C_EnvProjectedTexture sizeof 2264)
// Canonical Source 2 C_EnvProjectedTexture header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IProjectedTexSceneWorld {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void DestroySceneLight(void* pLight); // slot 19 (+0x98)
};

struct CProjectedTexResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle dtor (client.dll:0x304604)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CProjectedTexResourceBinding, m_nFlags) == 0x10, "CProjectedTexResourceBinding::m_nFlags");
static_assert(offsetof(CProjectedTexResourceBinding, m_nRefCount) == 0x18, "CProjectedTexResourceBinding::m_nRefCount");

class IProjectedTexResourceSystem {
public:
    virtual void v00();
    virtual void v01();
    virtual void OnResourceZeroRef(CProjectedTexResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void v03();
    virtual void NotifyResourceUnbind(CProjectedTexResourceBinding* pBinding, int32_t nReason, CProjectedTexResourceBinding** ppSlot); // slot 4 (+0x20)
};

extern IProjectedTexSceneWorld* g_pProjectedTexSceneWorld;         // src: client.dll:0x111bd50
extern IProjectedTexResourceSystem* g_pProjectedTexResourceSystem; // src: client.dll:0x111bc68
extern long g_nActiveProjectedTextureCount;                        // src: client.dll:0x1158738

struct CProjectedTexStrongHandle {
    CProjectedTexResourceBinding* m_pBinding; // +0x00

    ~CProjectedTexStrongHandle();
};
static_assert(sizeof(CProjectedTexStrongHandle) == 0x08, "CProjectedTexStrongHandle size");

class CProjectedTextureBase {
public:
    CProjectedTextureBase(); // called by ops 2 and 4 of the schema class ops client.dll:0x304650
    CProjectedTextureBase& operator=(const CProjectedTextureBase& other); // src: client.dll:0x304730
    // vtable client.dll:0xe6ff18; the subclass repeats it at +0x6e8 (client.dll:0xd9da30, six slots)
    virtual CSchemaClassBinding* Schema_DynamicBinding();  // slot 0: client.dll:0x7f4850
    virtual ~CProjectedTextureBase();                      // slot 1: client.dll:0x7f4ab0
    virtual void SetLightOrigin(const Vector& vecOrigin);  // slot 2: client.dll:0x7f4b90 guess: name (stores +0x174)
    virtual const Vector& GetLightOrigin();                // slot 3: client.dll:0x7f4bb0
    virtual void SetLightAngles(const QAngle& angles);     // slot 4: client.dll:0x7f4bc0 guess: name (stores +0x180)
    virtual const QAngle& GetLightAngles();                // slot 5

    uint32_t m_nReserved08;                    // +0x0008
    CBaseHandle m_hTargetEntity;               // +0x000c (12)
    bool m_bState;                             // +0x0010 (16)
    bool m_bAlwaysUpdate;                      // +0x0011 (17)
    uint8_t m_nAlign12[2];                     // +0x0012..+0x0014
    float m_flLightFOV;                        // +0x0014 (20)
    bool m_bEnableShadows;                     // +0x0018 (24)
    bool m_bSimpleProjection;                  // +0x0019 (25)
    bool m_bLightOnlyTarget;                   // +0x001a (26)
    bool m_bLightWorld;                        // +0x001b (27)
    bool m_bCameraSpace;                       // +0x001c (28)
    uint8_t m_nAlign1D[3];                     // +0x001d..+0x0020
    float m_flBrightnessScale;                 // +0x0020 (32)
    uint32_t m_LightColor;                     // +0x0024 (36)
    float m_flIntensity;                       // +0x0028 (40)
    float m_flLinearAttenuation;               // +0x002c (44)
    float m_flQuadraticAttenuation;            // +0x0030 (48)
    bool m_bVolumetric;                        // +0x0034 (52)
    uint8_t m_nAlign35[3];                     // +0x0035..+0x0038
    float m_flVolumetricIntensity;             // +0x0038 (56)
    float m_flNoiseStrength;                   // +0x003c (60)
    float m_flFlashlightTime;                  // +0x0040 (64)
    int32_t m_nNumPlanes;                      // +0x0044 (68)
    float m_flPlaneOffset;                     // +0x0048 (72)
    float m_flColorTransitionTime;             // +0x004c (76)
    float m_flAmbient;                         // +0x0050 (80)
    char m_SpotlightTextureName[260];          // +0x0054 (84)
    int32_t m_nSpotlightTextureFrame;          // +0x0158 (344)
    int32_t m_nShadowQuality;                  // +0x015c (348)
    float m_flNearZ;                           // +0x0160 (352)
    float m_flFarZ;                            // +0x0164 (356)
    float m_flProjectionSize;                  // +0x0168 (360)
    float m_flRotation;                        // +0x016c (364)
    bool m_bFlipHorizontal;                    // +0x0170 (368)
    uint8_t m_Opaque171[0x1f];                 // +0x0171..+0x0190 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase state before texture handle (+0x190)
    CProjectedTexStrongHandle m_hTexture;      // +0x0190 (+0x878 on C_EnvProjectedTexture)
    uint8_t m_Opaque198[0x40];                 // +0x0198..+0x01d8 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase state before scene light (+0x1d8)
    void* m_pSceneLight;                       // +0x01d8 (+0x8c0 on C_EnvProjectedTexture)
    uint64_t m_nReserved1E0;                   // +0x01e0..+0x01e8
};
static_assert(offsetof(CProjectedTextureBase, m_hTargetEntity) == 0x0c, "CProjectedTextureBase::m_hTargetEntity");
static_assert(offsetof(CProjectedTextureBase, m_SpotlightTextureName) == 0x54, "CProjectedTextureBase::m_SpotlightTextureName");
static_assert(offsetof(CProjectedTextureBase, m_hTexture) == 0x190, "CProjectedTextureBase::m_hTexture");
static_assert(offsetof(CProjectedTextureBase, m_pSceneLight) == 0x1d8, "CProjectedTextureBase::m_pSceneLight");
static_assert(sizeof(CProjectedTextureBase) == 488, "CProjectedTextureBase size");

class C_EnvProjectedTexture : public C_BaseModelEntity, public CProjectedTextureBase {
public:
    void* m_pCallbackHandle; // +0x08d0

    CSchemaClassBinding* Schema_DynamicBinding() override; // src: client.dll:0x304540
    ~C_EnvProjectedTexture() override;                     // src: client.dll:0x304550
    void SetLightOrigin(const Vector& vecOrigin) override; // src: client.dll:0x7f59b0
    const Vector& GetLightOrigin() override;               // src: client.dll:0x7f59e0
    void SetLightAngles(const QAngle& angles) override;    // src: client.dll:0x7f5a10
    const QAngle& GetLightAngles() override;               // src: client.dll:0x7f5a40
};
static_assert(offsetof(C_EnvProjectedTexture, m_hTexture) == 0x878, "C_EnvProjectedTexture::m_hTexture");
static_assert(offsetof(C_EnvProjectedTexture, m_pSceneLight) == 0x8c0, "C_EnvProjectedTexture::m_pSceneLight");
static_assert(sizeof(C_EnvProjectedTexture) == 2264, "C_EnvProjectedTexture size");
