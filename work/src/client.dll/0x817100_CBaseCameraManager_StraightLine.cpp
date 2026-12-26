// src: RTTI (.?AVCBaseCameraManager@@ in client.dll, vtables 0xe834b0 & 0xe83600;
//      str "C:\buildworker\dac_rel_win64\build\src\game\client\cameramanager_base.cpp" @ 0xe7d630;
//      RTTI .?AVCNoClipCamera@@ @ 0x10dcf90)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 CBaseCameraManager & CGameEventListener straight-line methods (8 RVAs):
//   ~CGameEventListener (0x0ed420, 99 B), ~CBaseCameraManager (0x816d00, 224 B),
//   OnGameEvent (0x817100, 60 B), OnSlotEvent (0x817140, 58 B),
//   SetCamera (0x817200, 207 B), IsInNoClipCamera (0x817380, 73 B),
//   FireGameEvent adjustor{8} (0x817e30, 55 B), ShutdownCameras (0x818110, 131 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <typeinfo>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/gameeventlistener.h"

class CBaseCamera {
public:
    virtual ~CBaseCamera() {}                      // slot 0 (+0x00)
    virtual void v01();                            // slot 1 (+0x08)
    virtual void UpdateOrigin();                   // slot 2 (+0x10)
    virtual void UpdateAngles();                   // slot 3 (+0x18)
    virtual void UpdateFOV();                      // slot 4 (+0x20)
    virtual void v05();                            // slot 5 (+0x28)
    virtual void OnActivate(CBaseCamera* pPrev);   // slot 6 (+0x30)
    virtual void OnDeactivate();                   // slot 7 (+0x38)
    virtual void OnGameEvent(IGameEvent* pEvent);  // slot 8 (+0x40)
    virtual void OnSlotEvent(int32_t nValue);      // slot 9 (+0x48)
};

class CNoClipCamera : public CBaseCamera {
public:
    virtual ~CNoClipCamera() {}
};

struct CCameraListenerList {
    ~CCameraListenerList(); // src: client.dll:0x70d160

    int32_t m_Size;
    int32_t m_nAlign04;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    bool m_bShuttingDown;
};
static_assert(sizeof(CCameraListenerList) == 0x20, "CCameraListenerList size");

class ICameraManager {
public:
    virtual ~ICameraManager() {}                                         // slot 0 (+0x00)
    virtual void v01() = 0;                                              // slot 1 (+0x08)
    virtual void v02() = 0;                                              // slot 2 (+0x10)
    virtual void OnGameEvent(IGameEvent* pEvent) = 0;                    // slot 3 (+0x18)
    virtual void v04() = 0;                                              // slot 4 (+0x20)
    virtual void OnSlotEvent(int32_t nValue) = 0;                        // slot 5 (+0x28)
    virtual void v06() = 0;                                              // slot 6 (+0x30)
    virtual void v07() = 0;                                              // slot 7 (+0x38)
    virtual float GetCurrentTime() = 0;                                  // slot 8 (+0x40)
    virtual void SetCamera(CBaseCamera* pCamera, float flDuration) = 0;  // slot 9 (+0x48)
    virtual void v10() = 0;                                              // slot 10 (+0x50)
    virtual void v11() = 0;                                              // slot 11 (+0x58)
    virtual bool IsInNoClipCamera() = 0;                                 // slot 12 (+0x60)
    virtual void v13() = 0;                                              // slot 13 (+0x68)
    virtual void v14() = 0;                                              // slot 14 (+0x70)
    virtual bool IsDefaultOrCachedCamera(CBaseCamera* pCamera) = 0;      // slot 15 (+0x78)
};

extern C_BasePlayer* g_pLocalPlayerCam; // src: client.dll:0x11622d8

class CBaseCameraManager : public ICameraManager, public CGameEventListener {
public:
    virtual ~CBaseCameraManager() override;
    virtual void v01() override;
    virtual void v02() override;
    virtual void OnGameEvent(IGameEvent* pEvent) override;
    virtual void v04() override;
    virtual void OnSlotEvent(int32_t nValue) override;
    virtual void v06() override;
    virtual void v07() override;
    virtual float GetCurrentTime() override;
    virtual void SetCamera(CBaseCamera* pCamera, float flDuration) override;
    virtual void v10() override;
    virtual void v11() override;
    virtual bool IsInNoClipCamera() override;
    virtual void v13() override;
    virtual void v14() override;
    virtual bool IsDefaultOrCachedCamera(CBaseCamera* pCamera) override;

    virtual void FireGameEvent(IGameEvent* pEvent) override;

    void ShutdownCameras();

    int32_t m_nSplitScreenSlot;           // +0x18
    int32_t m_nReserved1C;                // +0x1c
    CBaseCamera* m_pDefaultCamera;        // +0x20
    CBaseCamera* m_pCurrentCamera;        // +0x28
    CBaseCamera* m_pPreviousCamera;       // +0x30
    bool m_bTransitioning;                // +0x38
    float m_flTransitionStartTime;        // +0x3c
    float m_flTransitionDuration;         // +0x40
    float m_flTransitionFraction;         // +0x44
    int32_t m_nDemoSkipEventID;           // +0x48
    int32_t m_nReserved4C;                // +0x4c
    CCameraListenerList m_ListenerList;   // +0x50..+0x70
};
static_assert(offsetof(CBaseCameraManager, m_nSplitScreenSlot) == 0x18, "CBaseCameraManager::m_nSplitScreenSlot offset");
static_assert(offsetof(CBaseCameraManager, m_pDefaultCamera) == 0x20, "CBaseCameraManager::m_pDefaultCamera offset");
static_assert(offsetof(CBaseCameraManager, m_pCurrentCamera) == 0x28, "CBaseCameraManager::m_pCurrentCamera offset");
static_assert(offsetof(CBaseCameraManager, m_pPreviousCamera) == 0x30, "CBaseCameraManager::m_pPreviousCamera offset");
static_assert(offsetof(CBaseCameraManager, m_bTransitioning) == 0x38, "CBaseCameraManager::m_bTransitioning offset");
static_assert(offsetof(CBaseCameraManager, m_flTransitionDuration) == 0x40, "CBaseCameraManager::m_flTransitionDuration offset");
static_assert(offsetof(CBaseCameraManager, m_nDemoSkipEventID) == 0x48, "CBaseCameraManager::m_nDemoSkipEventID offset");
static_assert(offsetof(CBaseCameraManager, m_ListenerList) == 0x50, "CBaseCameraManager::m_ListenerList offset");
static_assert(sizeof(CBaseCameraManager) == 0x70, "CBaseCameraManager size");

// client.dll:0x816d00 (224 B, scalar deleting destructor)
CBaseCameraManager::~CBaseCameraManager() {
    if (m_pDefaultCamera != m_pCurrentCamera) {
        delete m_pCurrentCamera;
        m_pCurrentCamera = nullptr;
    }
    if (m_pDefaultCamera != m_pPreviousCamera) {
        delete m_pPreviousCamera;
        m_pPreviousCamera = nullptr;
    }
}

// client.dll:0x817100 (60 B)
void CBaseCameraManager::OnGameEvent(IGameEvent* pEvent) {
    if (m_pPreviousCamera) {
        m_pPreviousCamera->OnGameEvent(pEvent);
    }
    if (m_pCurrentCamera) {
        m_pCurrentCamera->OnGameEvent(pEvent);
    }
}

// client.dll:0x817140 (58 B)
void CBaseCameraManager::OnSlotEvent(int32_t nValue) {
    if (m_pPreviousCamera) {
        m_pPreviousCamera->OnSlotEvent(nValue);
    }
    if (m_pCurrentCamera) {
        m_pCurrentCamera->OnSlotEvent(nValue);
    }
}

// client.dll:0x817200 (207 B)
void CBaseCameraManager::SetCamera(CBaseCamera* pCamera, float flDuration) {
    if (!pCamera) {
        return;
    }
    if (m_pCurrentCamera != pCamera) {
        m_pPreviousCamera = m_pCurrentCamera;
        m_pCurrentCamera = pCamera;
        if (m_pPreviousCamera) {
            m_pPreviousCamera->OnDeactivate();
        }
        m_pCurrentCamera->OnActivate(m_pPreviousCamera);
        m_pCurrentCamera->UpdateOrigin();
        m_pCurrentCamera->UpdateAngles();
        m_pCurrentCamera->UpdateFOV();
        m_flTransitionDuration = flDuration;
        m_flTransitionStartTime = GetCurrentTime();
        m_flTransitionFraction = 0.0f;
        m_bTransitioning = true;
        if (flDuration == 0.0f) {
            m_bTransitioning = false;
            if (!IsDefaultOrCachedCamera(m_pPreviousCamera)) {
                delete m_pPreviousCamera;
            }
            m_pPreviousCamera = nullptr;
        }
    }
}

// client.dll:0x817380 (73 B)
bool CBaseCameraManager::IsInNoClipCamera() {
    if (g_pLocalPlayerCam && g_pLocalPlayerCam->m_MoveType == 8 && m_pCurrentCamera &&
        typeid(*m_pCurrentCamera) == typeid(CNoClipCamera)) {
        return true;
    }
    return false;
}

// client.dll:0x817e30 (55 B, secondary vtable adjustor{8})
void CBaseCameraManager::FireGameEvent(IGameEvent* pEvent) {
    if (pEvent->GetID() == m_nDemoSkipEventID) {
        OnGameEvent(pEvent);
    }
}

// client.dll:0x818110 (131 B)
void CBaseCameraManager::ShutdownCameras() {
    bool bDeleteDefault = (m_pDefaultCamera != m_pCurrentCamera && m_pDefaultCamera != m_pPreviousCamera);
    delete m_pCurrentCamera;
    m_pCurrentCamera = nullptr;
    delete m_pPreviousCamera;
    m_pPreviousCamera = nullptr;
    if (bDeleteDefault) {
        delete m_pDefaultCamera;
    }
    m_pDefaultCamera = nullptr;
}
