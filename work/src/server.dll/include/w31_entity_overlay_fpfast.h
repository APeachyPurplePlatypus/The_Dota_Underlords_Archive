#pragma once
// src: RTTI & datamap (CEnvScreenOverlay::InputStopOverlay in server.dll);
//      schema (work/schemas/server.dll.json: CEnvScreenOverlay 0x4c8 [5 fields], base CPointEntity 0x440);
//      str ("env_screenoverlay %s has no overlays to display.\n");
//      imp (tier0.dll!Warning);
//      reads frozen work/include/source2/ headers and work/src/server.dll/include/networkvar.h read-only.
// Standalone Source 2 server CEnvScreenOverlay stop-overlay input handler header (/fp:fast).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "networkvar.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

// ---- CEnvScreenOverlayStopOps (schema server.dll.json CEnvScreenOverlay: sizeof 0x4c8, 5 fields, base CPointEntity 0x440) ----
class CEnvScreenOverlayStopOps : public CPointEntity {
public:
    typedef CEnvScreenOverlayStopOps ThisClass;

    void InputStopOverlay(); // server.dll:0x828680 (175 B, exact-refs)

    CUtlSymbolLarge m_iszOverlayNames[10]; // +0x440..+0x490 (schema)
    float m_flOverlayTimes[10];            // +0x490..+0x4b8 (schema)
    CNetworkVar(float, m_flStartTime);     // +0x4b8 (schema)
    CNetworkVar(int32_t, m_iDesiredOverlay); // +0x4bc (schema)
    CNetworkVar(bool, m_bIsActive);        // +0x4c0 (schema)
};
static_assert(offsetof(CEnvScreenOverlayStopOps, m_iszOverlayNames) == 0x440, "m_iszOverlayNames");
static_assert(offsetof(CEnvScreenOverlayStopOps, m_flStartTime) == 0x4b8, "m_flStartTime");
static_assert(offsetof(CEnvScreenOverlayStopOps, m_bIsActive) == 0x4c0, "m_bIsActive");
static_assert(sizeof(CEnvScreenOverlayStopOps) == 0x4c8, "CEnvScreenOverlayStopOps size");
