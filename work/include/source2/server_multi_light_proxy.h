#pragma once
// src: RTTI (.?AVCMultiLightProxy@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMultiLightProxy 0x480 [8 fields], base CLogicalEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMultiLightProxy header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utlvector.h"

class CLightEntity;
struct inputdata_t;

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

void Server_MultiLightProxyRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390

// ---- CMultiLightProxy (schema server.dll.json: sizeof 0x480, 8 fields, base CLogicalEntity) ----
class CMultiLightProxy : public CLogicalEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3d0140 (197 B)
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x3d1070 (299 B)
    void InputFlickerLights(inputdata_t& inputdata); // server.dll:0x3d0940 (354 B, datadesc 0x3cfa00)
    void InputDisableLights(inputdata_t& inputdata); // server.dll:0x3d0ab0 (354 B, datadesc 0x3cfa00)
    void RestoreFlashlightThink();                   // server.dll:0x3d0cf0 (396 B, datadesc 0x3cfa00)
    void ApproachBrightnessThink();                  // server.dll:0x3d0e80 (482 B, datadesc 0x3cfa00)

    CUtlSymbolLarge m_iszLightNameFilter;             // +0x440
    CUtlSymbolLarge m_iszLightClassFilter;            // +0x448
    float m_flLightRadiusFilter;                      // +0x450
    float m_flBrightnessDelta;                        // +0x454
    bool m_bPerformScreenFade;                        // +0x458
    float m_flTargetBrightnessMultiplier;             // +0x45c
    float m_flCurrentBrightnessMultiplier;            // +0x460
    CUtlVector<CHandle<CLightEntity>> m_vecLights;    // +0x468..+0x480 (datadesc 0x3cfa00)
};
static_assert(offsetof(CMultiLightProxy, m_iszLightNameFilter) == 0x440, "CMultiLightProxy::m_iszLightNameFilter");
static_assert(offsetof(CMultiLightProxy, m_flTargetBrightnessMultiplier) == 0x45c, "CMultiLightProxy::m_flTargetBrightnessMultiplier");
static_assert(offsetof(CMultiLightProxy, m_flCurrentBrightnessMultiplier) == 0x460, "CMultiLightProxy::m_flCurrentBrightnessMultiplier");
static_assert(offsetof(CMultiLightProxy, m_vecLights) == 0x468, "CMultiLightProxy::m_vecLights");
static_assert(sizeof(CMultiLightProxy) == 0x480, "CMultiLightProxy size");
