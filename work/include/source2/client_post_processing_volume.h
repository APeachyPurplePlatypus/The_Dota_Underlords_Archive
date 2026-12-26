#pragma once
// src: schema (work/schemas/client.dll.json: C_PostProcessingVolume sizeof 0x730 [11 fields])
//      RTTI (.?AVC_PostProcessingVolume@@, .?AVCGameEventListener@@ in client.dll:0x291440)
// Canonical Source 2 C_PostProcessingVolume header (reads client_base_trigger.h & gameeventlistener.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_base_trigger.h"
#include "gameeventlistener.h"

class IPostProcessGlowSystem {
public:
    virtual void v00();
    virtual void v01();
    virtual void UnregisterEntity(uint32_t hEnt); // slot 2 (+0x10)
};

extern IPostProcessGlowSystem* g_pPostProcessGlowSys;           // src: client.dll:0x10ab850
extern void PostProcess_BaseUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

class C_PostProcessingVolume : public C_BaseTrigger, public CGameEventListener {
public:
    void UpdateOnRemove(); // src: client.dll:0x291440

    uint64_t m_hPostSettings;                 // +0x0700
    float m_flFadeDuration;                   // +0x0708
    float m_flMinLogExposure;                 // +0x070c
    float m_flMaxLogExposure;                 // +0x0710
    float m_flMinExposure;                    // +0x0714
    float m_flMaxExposure;                    // +0x0718
    float m_flExposureCompensation;           // +0x071c
    float m_flExposureFadeSpeedUp;            // +0x0720
    float m_flExposureFadeSpeedDown;          // +0x0724
    bool m_bMaster;                           // +0x0728
    bool m_bExposureControl;                  // +0x0729
    uint8_t m_nTailAlign[6];                  // +0x072a..+0x0730
};
static_assert(offsetof(C_PostProcessingVolume, m_bRegisteredForEvents) == 0x6f8, "C_PostProcessingVolume::m_bRegisteredForEvents");
static_assert(offsetof(C_PostProcessingVolume, m_hPostSettings) == 0x700, "C_PostProcessingVolume::m_hPostSettings");
static_assert(offsetof(C_PostProcessingVolume, m_bMaster) == 0x728, "C_PostProcessingVolume::m_bMaster");
static_assert(offsetof(C_PostProcessingVolume, m_bExposureControl) == 0x729, "C_PostProcessingVolume::m_bExposureControl");
static_assert(sizeof(C_PostProcessingVolume) == 0x730, "C_PostProcessingVolume size");
