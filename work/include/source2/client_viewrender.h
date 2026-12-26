#pragma once
// src: RTTI (.?AVCViewRender@@, .?AVIViewRender@@ in client.dll)
// Canonical Source 2 CViewRender header (standalone, 0 overlap with frozen headers).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct CCommandContext;
struct CCommand;

struct CVrResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix
    uint64_t m_nFlags;        // +0x10
    int32_t m_nRefCount;      // +0x18
};
static_assert(offsetof(CVrResourceBinding, m_nFlags) == 0x10, "CVrResourceBinding::m_nFlags");
static_assert(offsetof(CVrResourceBinding, m_nRefCount) == 0x18, "CVrResourceBinding::m_nRefCount");

class IVrResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void ReleaseResource(CVrResourceBinding* pBinding);                                // slot 2 (+0x10)
    virtual void TrackAddRef(CVrResourceBinding* pBinding, int32_t nKind, void* pHandleAddr);  // slot 3 (+0x18)
    virtual void TrackRelease(CVrResourceBinding* pBinding, int32_t nKind, void* pHandleAddr); // slot 4 (+0x20)
};

extern IVrResourceSystem* g_pVrResourceSystem; // src: client.dll:0x111bc68

struct CVrStrongHandle {
    CVrResourceBinding* m_pBinding; // +0x00

    // Drops the reference and clears the handle (inlined at client.dll:0x8a3d0d and 0x8a3da4). guess: name
    void Release() {
        if (m_pBinding && g_pVrResourceSystem) {
            if ((m_pBinding->m_nFlags & 0x20u) != 0) {
                g_pVrResourceSystem->TrackRelease(m_pBinding, 2, &m_pBinding);
            }
            // volatile: lock dec refcount at client.dll:0x8a3d39
            _InterlockedDecrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
            if (g_pVrResourceSystem) {
                // volatile: atomic refcount load at client.dll:0x8a3d4a
                int32_t nRef = *static_cast<const volatile int32_t*>(static_cast<const void*>(&m_pBinding->m_nRefCount));
                if (nRef == 0) {
                    g_pVrResourceSystem->ReleaseResource(m_pBinding);
                }
            }
            m_pBinding = nullptr;
        }
    }

    void Assign(CVrResourceBinding* pNew) {
        if (m_pBinding && g_pVrResourceSystem) {
            if ((m_pBinding->m_nFlags & 0x20u) != 0) {
                g_pVrResourceSystem->TrackRelease(m_pBinding, 2, &m_pBinding);
            }
            // volatile: lock dec refcount at client.dll:0x8ab130
            _InterlockedDecrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
            if (g_pVrResourceSystem) {
                // volatile: atomic refcount load at client.dll:0x8ab143
                int32_t nRef = *static_cast<const volatile int32_t*>(static_cast<const void*>(&m_pBinding->m_nRefCount));
                if (nRef == 0) {
                    g_pVrResourceSystem->ReleaseResource(m_pBinding);
                }
            }
        }
        IVrResourceSystem* pResSys = g_pVrResourceSystem;
        m_pBinding = pNew;
        if (pNew) {
            if ((pNew->m_nFlags & 0x20u) != 0) {
                pResSys->TrackAddRef(pNew, 2, &m_pBinding);
            }
            // volatile: lock inc refcount at client.dll:0x8ab184
            _InterlockedIncrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
        }
    }
};
static_assert(sizeof(CVrStrongHandle) == 0x08, "CVrStrongHandle size");

struct alignas(4) CVrViewSetup {
    uint8_t m_Opaque00[0x424]; // +0x000..+0x424 // RULE-EXCEPTION: filler-member, opaque CViewSetup fields before m_flZFar (+0x424)
    float m_flZFar;            // +0x424 Source SDK zFar: scaled by 0.999 for sky glows, client.dll:0x862312
    uint8_t m_Opaque428[0x478]; // +0x428..+0x8a0 // RULE-EXCEPTION: filler-member, opaque CViewSetup fields after m_flZFar (sizeof 0x8a0)

    void CopyFrom(const CVrViewSetup* pSrc); // src: client.dll:0x2c5690
};
static_assert(sizeof(CVrViewSetup) == 0x8a0, "CVrViewSetup size");
static_assert(offsetof(CVrViewSetup, m_flZFar) == 0x424, "CVrViewSetup::m_flZFar");

template <class T>
class CWeakHandle; // resource_strong_handle.h
struct InfoForResourceTypeIMaterial2;

class IViewRender {
public:
    virtual void Init();          // slot 0 (Source SDK iviewrender.h order): client.dll:0x8a3c30
    virtual void LevelInit();     // slot 1: client.dll:0x8a3d70
    virtual void LevelShutdown(); // slot 2 (+0x10): client.dll:0x8a3e90, called by client.dll:0x77792c
    virtual void Shutdown();      // slot 3 (+0x18): Source SDK order, called by client.dll:0x81b725
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void OnRenderStart(); // slot 7 (+0x38): client.dll:0x8ab5c0 guess: name (Source SDK)
    virtual const CVrViewSetup* GetViewSetup(int32_t nSlot) const; // slot 8 (+0x40): client.dll:0x8a4330 (-1 is the first one) guess: name
    virtual bool CullBox(const __m128& vecMins, const __m128& vecMaxs, int32_t nSlot) const; // (planes at +0x30 of the view) slot 9 (+0x48): client.dll:0x8a4350 guess: name
    virtual const CVrViewSetup* GetPlayerViewSetup() const; // slot 10 (+0x50): called by client.dll:0x862300 guess: name (Source SDK)
    virtual void v11(); virtual void v12();
    virtual void SetScreenOverlayMaterial(CWeakHandle<InfoForResourceTypeIMaterial2> hMaterial); // slot 13 (+0x68): called by client.dll:0x8aa700 (Source SDK name)
    virtual CWeakHandle<InfoForResourceTypeIMaterial2> GetScreenOverlayMaterial(); // slot 14 (+0x70): called by client.dll:0x8aa700 (Source SDK name)
    virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual float GetZFar(); // slot 21 (+0xa8): client.dll:0x8a4490 (Source SDK view.cpp name and body: r_farz, r_mapextents, fog farz)
};

extern IViewRender* view; // src: client.dll:0x118f358 (Source SDK name)

// State that CViewRender::Init and LevelInit put back to its defaults (inlined at client.dll:0x8a3ce9 and 0x8a3d81);
// roles unresolved, the constructor 0x6cf040 is the only other writer. guess: grouping and names
struct CVrResetState {
    int32_t m_nIndexA;       // +0x00
    int32_t m_nIndexB;       // +0x04
    bool m_bActive;          // +0x08
    float m_flValueA;        // +0x0c
    float m_flValueB;        // +0x10
    CVrStrongHandle m_hResource; // +0x18

    void Reset() {
        m_nIndexA = -1;
        m_nIndexB = -1;
        m_bActive = false;
        m_flValueA = 0.0f;
        m_flValueB = 0.0f;
        m_hResource.Release();
    }
};
static_assert(sizeof(CVrResetState) == 0x20, "CVrResetState size");

class CViewRender : public IViewRender {
public:
    void Init() override;
    void LevelInit() override;
    void OnRenderStart() override;
    float GetZFar() override;

    uint8_t m_Opaque08[0x08];       // +0x0008..+0x0010 // RULE-EXCEPTION: filler-member, opaque CViewRender header before m_ViewSetup (+0x10)
    CVrViewSetup m_ViewSetup;       // +0x0010..+0x08b0
    CVrViewSetup m_SavedViewSetup;  // +0x08b0..+0x1150
    bool m_bInSetupView;            // +0x1150
    uint8_t m_Opaque1151[0x8b7];    // +0x1151..+0x1a08 // RULE-EXCEPTION: filler-member, opaque CViewRender fields before m_hPostProcess (+0x1a08)
    CVrStrongHandle m_hPostProcess; // +0x1a08
    uint8_t m_Opaque1a10[0x74];     // +0x1a10..+0x1a84 // RULE-EXCEPTION: filler-member, opaque CViewRender fields before m_flScreenFadeMinSize (+0x1a84)
    float m_flScreenFadeMinSize;    // +0x1a84, a thousand times the argument of "screenfademinsize"; guess: name
    float m_flScreenFadeMaxSize;    // +0x1a88, the same of "screenfademaxsize"; guess: name
    uint8_t m_Opaque1a8c[4];        // +0x1a8c // RULE-EXCEPTION: filler-member, unknown field before m_ResetState (+0x1a90)
    CVrResetState m_ResetState;     // +0x1a90 guess: name

    void CopySavedViewSetup();
    // Handlers of the member commands "screenfademinsize" / "screenfademaxsize" (names: public SDK game/client/viewrender.h).
    void OnScreenFadeMinSize(const CCommandContext& context, const CCommand& args); // client.dll:0x8ab1d0
    void OnScreenFadeMaxSize(const CCommandContext& context, const CCommand& args); // client.dll:0x8ab210
    void SetPostProcessHandle(const CVrStrongHandle& hNew);
};
static_assert(offsetof(CViewRender, m_ViewSetup) == 0x10, "CViewRender::m_ViewSetup");
static_assert(offsetof(CViewRender, m_SavedViewSetup) == 0x8b0, "CViewRender::m_SavedViewSetup");
static_assert(offsetof(CViewRender, m_bInSetupView) == 0x1150, "CViewRender::m_bInSetupView");
static_assert(offsetof(CViewRender, m_hPostProcess) == 0x1a08, "CViewRender::m_hPostProcess");
static_assert(offsetof(CViewRender, m_flScreenFadeMinSize) == 0x1a84, "CViewRender::m_flScreenFadeMinSize");
static_assert(offsetof(CViewRender, m_ResetState) == 0x1a90, "CViewRender::m_ResetState");
