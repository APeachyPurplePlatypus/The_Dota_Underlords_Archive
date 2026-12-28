#pragma once
// src: schema (work/schemas/client.dll.json: C_ColorCorrectionVolume sizeof 0x820 [10 fields])
//      RTTI (.?AVC_ColorCorrectionVolume@@ in client.dll:0x7ef920, 0x7efc80, 0x7efce0)
// Canonical Source 2 C_ColorCorrectionVolume header (reads client_base_trigger.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_base_trigger.h"

class IColorCorrectionMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual uint64_t AddColorCorrection(const char* pszName, const char* pszLookup); // slot 18 (+0x90)
    virtual void RemoveColorCorrection(uint64_t hCC); // slot 19 (+0x98)
};

class IColorCorrGlowSystem {
public:
    virtual void v00();
    virtual void v01();
    virtual void UnregisterEntity(uint32_t hEnt); // slot 2 (+0x10)
};

class C_ColorCorrectionVolume;

struct CColorCorrVolumeList {
    union {
        struct {
            int32_t m_Size;                           // +0x00
            uint32_t m_nAlign04;                      // +0x04
            C_ColorCorrectionVolume** m_pElements;    // +0x08
        };
        CUtlVector<C_ColorCorrectionVolume*> m_Volumes;
    };

    CColorCorrVolumeList() = delete;
    ~CColorCorrVolumeList() = delete;
};
static_assert(offsetof(CColorCorrVolumeList, m_pElements) == 0x08, "CColorCorrVolumeList::m_pElements");
static_assert(sizeof(CColorCorrVolumeList) == sizeof(CUtlVector<C_ColorCorrectionVolume*>), "CColorCorrVolumeList size");

extern IColorCorrectionMgr* g_pColorCorrectionMgr;  // src: client.dll:0x111bc80
extern CColorCorrVolumeList g_ColorCorrVolumes;     // src: client.dll:0x115c2b8
extern IColorCorrGlowSystem* g_pColorCorrGlowSys;   // src: client.dll:0x10ab850
extern void ColorCorr_BaseUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0
extern void ColorCorr_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t updateType); // src: client.dll:0x7ca2b0
extern int V_sprintf_safe(char (&pDest)[260], const char* pFormat, ...); // src: client.dll:0x2d26a0

class C_ColorCorrectionVolume : public C_BaseTrigger {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_LastEnterWeight;      // +0x06f0
    float m_LastEnterTime;        // +0x06f4
    float m_LastExitWeight;       // +0x06f8
    float m_LastExitTime;         // +0x06fc
    bool m_bEnabled = false;              // +0x0700 (schema span 4 B)
    uint8_t m_nEnabledAlign[3];   // +0x0701..+0x0704
    float m_MaxWeight = 0.0f;            // +0x0704
    float m_FadeDuration = 0.0f;         // +0x0708
    float m_Weight = 0.0f;               // +0x070c
    char m_lookupFilename[264];   // +0x0710..+0x0818
    uint64_t m_CCHandle = 0;          // +0x0818

    void UpdateOnRemove(); // src: client.dll:0x7ef920
    void OnDataChanged(int32_t updateType); // src: client.dll:0x7efa10
    void EnterVolume();    // src: client.dll:0x7efc80
    void ExitVolume();     // src: client.dll:0x7efce0
};
static_assert(offsetof(C_ColorCorrectionVolume, m_LastEnterWeight) == 0x6f0, "C_ColorCorrectionVolume::m_LastEnterWeight");
static_assert(offsetof(C_ColorCorrectionVolume, m_Weight) == 0x70c, "C_ColorCorrectionVolume::m_Weight");
static_assert(offsetof(C_ColorCorrectionVolume, m_lookupFilename) == 0x710, "C_ColorCorrectionVolume::m_lookupFilename");
static_assert(offsetof(C_ColorCorrectionVolume, m_CCHandle) == 0x818, "C_ColorCorrectionVolume::m_CCHandle");
static_assert(sizeof(C_ColorCorrectionVolume) == 0x820, "C_ColorCorrectionVolume size");
