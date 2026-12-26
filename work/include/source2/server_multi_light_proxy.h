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

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

void Server_MultiLightProxyRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390

// ---- CMultiLightProxy (schema server.dll.json: sizeof 0x480, 8 fields, base CLogicalEntity) ----
class CMultiLightProxy : public CLogicalEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3d0140 (197 B)

    CUtlSymbolLarge m_iszLightNameFilter;     // +0x440
    CUtlSymbolLarge m_iszLightClassFilter;    // +0x448
    float m_flLightRadiusFilter;              // +0x450
    float m_flBrightnessDelta;                // +0x454
    bool m_bPerformScreenFade;                // +0x458
    float m_flTargetBrightnessMultiplier;     // +0x45c
    float m_flCurrentBrightnessMultiplier;    // +0x460
    CUtlVectorRaw m_vecLights;                // +0x468..+0x480
};
static_assert(offsetof(CMultiLightProxy, m_iszLightNameFilter) == 0x440, "CMultiLightProxy::m_iszLightNameFilter");
static_assert(offsetof(CMultiLightProxy, m_flTargetBrightnessMultiplier) == 0x45c, "CMultiLightProxy::m_flTargetBrightnessMultiplier");
static_assert(offsetof(CMultiLightProxy, m_flCurrentBrightnessMultiplier) == 0x460, "CMultiLightProxy::m_flCurrentBrightnessMultiplier");
static_assert(offsetof(CMultiLightProxy, m_vecLights) == 0x468, "CMultiLightProxy::m_vecLights");
static_assert(sizeof(CMultiLightProxy) == 0x480, "CMultiLightProxy size");
