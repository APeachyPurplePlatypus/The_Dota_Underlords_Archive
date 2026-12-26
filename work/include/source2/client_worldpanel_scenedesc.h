#pragma once
// src: RTTI (.?AVCPanoramaWorldPanelSceneObjectDesc@@,
//            .?AV?$ISceneObjectDescBase@VCPanoramaWorldPanelSceneObject@@@@,
//            .?AVISceneObjectDesc@@, .?AVCSceneObject@@, .?AVCBasePanelSceneObject@@,
//            .?AVCPanoramaWorldPanelSceneObject@@ in client.dll)
//      str "panorama_world_panel" @ 0xd01058
// Canonical Source 2 CPanoramaWorldPanelSceneObjectDesc header.

#include "tier0_threadtools.h"
#include "resource_strong_handle.h"
#include "scene_object_desc.h"
#include <stddef.h>
#include <stdint.h>

typedef Vector CWpVec3;

struct CWpMatrix3x4 {
    float m[3][4];

    CWpVec3 GetOrigin() const {
        return CWpVec3{ m[0][3], m[1][3], m[2][3] };
    }
};
static_assert(sizeof(CWpMatrix3x4) == 0x30, "CWpMatrix3x4 size");

inline const CWpMatrix3x4& SceneObjectTransform(const CSceneObject* pObj) { return reinterpret_cast<const CWpMatrix3x4&>(pObj->m_mTransform); }

class CBasePanelSceneObject : public CSceneObject {
public:
    CBasePanelSceneObject() : m_nFieldE8(0), m_flDepthOffset(0.0f), m_nFlags108(0x10000), m_pField110(nullptr) {}
    CThreadMutex m_Mutex;         // +0xb0..+0xe0, destroyed at client.dll:0x078c06
    uint64_t m_nFieldE0;          // src: guess - unresolved +0xe0..+0xe8, width inferred
    uint32_t m_nFieldE8;          // cleared at client.dll:0x078989 (last render frame)
    CWpVec3 m_vLocalMins;         // +0xec..+0xf8
    CWpVec3 m_vLocalMaxs;         // +0xf8..+0x104
    float m_flDepthOffset;        // +0x104
    uint32_t m_nFlags108;         // +0x108 (packed bools: fullbright, opaque, depth-test, rtt-only)
    uint32_t m_nPad10C;           // +0x10c
    void* m_pField110;            // +0x110 (custom material override, client.dll:0x078db3)
    uint64_t m_nField118;         // +0x118
};
static_assert(offsetof(CBasePanelSceneObject, m_Mutex) == 0xb0, "CBasePanelSceneObject::m_Mutex");
static_assert(offsetof(CBasePanelSceneObject, m_vLocalMins) == 0xec, "CBasePanelSceneObject::m_vLocalMins");
static_assert(offsetof(CBasePanelSceneObject, m_vLocalMaxs) == 0xf8, "CBasePanelSceneObject::m_vLocalMaxs");
static_assert(offsetof(CBasePanelSceneObject, m_flDepthOffset) == 0x104, "CBasePanelSceneObject::m_flDepthOffset");
static_assert(sizeof(CBasePanelSceneObject) == 0x120, "CBasePanelSceneObject size");

// src: RTTI (.?AVIProceduralLayerRenderer@@ vtable client.dll:0xd08160; matches client_generate_mips_procedural_layer.h for ODR)
class IProceduralLayerRenderer {
public:
    virtual ~IProceduralLayerRenderer() {}
    virtual void RenderLayer(void* pContext, void* pCmdList) = 0;
};

// src: RTTI (.?AVCPanoramaWorldPanel_CPanoramaProceduralLayer@@ vtable client.dll:0xd08148: slot 0 0x0782d0, slot 1 0x078330)
class CPanoramaWorldPanel_CPanoramaProceduralLayer : public IProceduralLayerRenderer {
public:
    void RenderLayer(void* pContext, void* pCmdList) override;         // src: client.dll:0x0782d0
    ~CPanoramaWorldPanel_CPanoramaProceduralLayer() override = default; // src: client.dll:0x078330

    void* m_pWindow = nullptr; // +0x08 (set from CPanoramaWorldPanel::m_pWindow at client.dll:0x079eb9)
};
static_assert(sizeof(CPanoramaWorldPanel_CPanoramaProceduralLayer) == 0x10,
              "CPanoramaWorldPanel_CPanoramaProceduralLayer size");

class CPanoramaWorldPanelSceneObject : public CBasePanelSceneObject {
public:
    ~CPanoramaWorldPanelSceneObject() override = default;

    void* m_pWindow = nullptr;                                      // +0x120 (client.dll:0x079e33)
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTexture{nullptr}; // +0x128 (client.dll:0x078b28)
    CPanoramaWorldPanel_CPanoramaProceduralLayer m_ProceduralLayer; // +0x130..+0x140 (client.dll:0x078b2f)
    int32_t m_nBarrierState = 0;                                    // +0x140 (client.dll:0x079188)
    bool m_bGenerateMips = true;                                    // +0x144 (client.dll:0x078f43)
    bool m_bUseLinearSpace = false;                                 // +0x145 (client.dll:0x078dc3)
};
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_pWindow) == 0x120, "CPanoramaWorldPanelSceneObject::m_pWindow");
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_hTexture) == 0x128, "CPanoramaWorldPanelSceneObject::m_hTexture");
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_ProceduralLayer) == 0x130, "CPanoramaWorldPanelSceneObject::m_ProceduralLayer");
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_nBarrierState) == 0x140, "CPanoramaWorldPanelSceneObject::m_nBarrierState");
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_bGenerateMips) == 0x144, "CPanoramaWorldPanelSceneObject::m_bGenerateMips");
static_assert(offsetof(CPanoramaWorldPanelSceneObject, m_bUseLinearSpace) == 0x145, "CPanoramaWorldPanelSceneObject::m_bUseLinearSpace");
static_assert(sizeof(CPanoramaWorldPanelSceneObject) == 0x150, "CPanoramaWorldPanelSceneObject size");

struct CWpColor {
    uint8_t r, g, b, a;
};
static_assert(sizeof(CWpColor) == 4, "CWpColor size");

class IWpDebugOverlay {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void AddBoxOverlay(const CWpVec3& vOrigin, const CWpVec3& vMins, const CWpVec3& vMaxs,
                               const CWpVec3& vAngles, const CWpColor& clr, bool bNoDepth, double flDuration); // slot 15 (+0x78)
};

class IWpRenderContext {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51();
    virtual IWpDebugOverlay* GetDebugOverlay(); // slot 52 (+0x1a0)
};

struct CWpDrawEntry {
    uint8_t m_Opaque00[0x10];                 // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque scene draw entry prefix before m_pObj (+0x10)
    CPanoramaWorldPanelSceneObject* m_pObj;   // +0x10
};

extern CWpVec3 g_WpVecZero;    // src: client.dll:0x111d0b0
extern CWpVec3 g_WpAnglesZero; // src: client.dll:0x104a850

extern void WpDebugOverlayAddText(IWpDebugOverlay* pOverlay, const CWpVec3& vPos, int32_t nLine, float flDuration,
                                  int32_t r, int32_t g, int32_t b, int32_t a, double flScale, const char* pszFmt, ...); // src: client.dll:0x090460
extern void WpTransformAABB(const CWpMatrix3x4& mat, const CWpVec3& vLocalMins, const CWpVec3& vLocalMaxs,
                            CWpVec3& vWorldMins, CWpVec3& vWorldMaxs); // src: client.dll:0xadc9b0

class CPanoramaWorldPanelSceneObjectDesc : public ISceneObjectDescBase<CPanoramaWorldPanelSceneObject> {
public:
    void DrawDebugOverlay(void* pUnused1, CWpDrawEntry* pEntry, IWpRenderContext* pRenderCtx);
    void ComputeBounds(CPanoramaWorldPanelSceneObject* pObj);
};
