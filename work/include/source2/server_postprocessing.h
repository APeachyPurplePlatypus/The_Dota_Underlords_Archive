#pragma once
// src: RTTI (.?AVCPostProcessingVolume@@, .?AVCGameEventListener@@ in server.dll,
//      COLs off=0x0 & off=0x7e0, vtables 0xe1d918 & 0xe1e038);
//      schema (work/schemas/server.dll.json: CPostProcessingVolume 0x820 [11 fields], base CBaseTrigger 0x7e0);
//      reads server_trigger.h & gameeventlistener.h read-only.
// Standalone Source 2 server CPostProcessingVolume header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "gameeventlistener.h"

class CPostProcessingVolume;
struct InfoForResourceTypeCPostProcessingResource; // src: schema class name registered by op 0 of the class ops (server.dll:0x3d4400); tag of CStrongHandle<> m_hPostSettings

void Server_BaseTriggerStartTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);                  // src: server.dll:0x9700d0
void Server_PlayerAddPostProcessVolume(CBasePlayer* pPlayer, CPostProcessingVolume* pVolume); // src: server.dll:0x8f2e20

// ---- CPostProcessingVolume (schema server.dll.json: sizeof 0x820, 11 fields, base CBaseTrigger + CGameEventListener) ----
class CPostProcessingVolume
    : public CBaseTrigger
    , public CGameEventListener {
public:
    CPostProcessingVolume(); // server.dll:0x3d39f0 (schema class ops 0x3d4400)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    void FireGameEvent(IGameEvent* event) override {}

    void StartTouch(CBaseEntity* pOther);   // server.dll:0x3d4320 (73 B, slot 117)
    void Activate(int nActivateType);       // server.dll:0x3d4200 (slot 9)
    void EndTouch(CBaseEntity* pOther);     // server.dll:0x3d4370 (142 B, slot 119)
    void UpdateOnRemove();                  // server.dll:0x3d3bf0 (380 B, slot 10)
    void Enable();                          // server.dll:0x3d3d70 (slot 215); public Source SDK triggers.h CBaseTrigger::Enable
    void Disable();                         // server.dll:0x3d3f40 (slot 216); public Source SDK triggers.h CBaseTrigger::Disable

    void* m_hPostSettings;             // +0x7f0
    float m_flFadeDuration;            // +0x7f8
    float m_flMinLogExposure;          // +0x7fc
    float m_flMaxLogExposure;          // +0x800
    float m_flMinExposure;             // +0x804
    float m_flMaxExposure;             // +0x808
    float m_flExposureCompensation;    // +0x80c
    float m_flExposureFadeSpeedUp;     // +0x810
    float m_flExposureFadeSpeedDown;   // +0x814
    bool m_bMaster;                    // +0x818
    bool m_bExposureControl;           // +0x819
};
static_assert(offsetof(CPostProcessingVolume, m_hPostSettings) == 0x7f0, "CPostProcessingVolume::m_hPostSettings");
static_assert(offsetof(CPostProcessingVolume, m_bMaster) == 0x818, "CPostProcessingVolume::m_bMaster");
static_assert(sizeof(CPostProcessingVolume) == 0x820, "CPostProcessingVolume size");
