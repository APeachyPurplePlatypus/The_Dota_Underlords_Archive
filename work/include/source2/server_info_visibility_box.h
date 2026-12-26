#pragma once
// src: RTTI (.?AVCInfoVisibilityBox@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CInfoVisibilityBox 0x458 [3 fields], base CPointEntity 0x440);
//      str ("ENABLED", "DISABLED");
//      imp (tier0.dll!V_snprintf);
//      reads server_entities.h read-only.
// Standalone Source 2 server CInfoVisibilityBox engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

extern void* g_pVisBoxDebugOverlay; // src: server.dll:0x12b36a0

void BaseEntityUpdateOnRemove(CBaseEntity* pSelf); // src: server.dll:0x7d5ab0
int32_t Server_VisBoxBaseDrawDebugText(CBaseEntity* pSelf, uint64_t nFlags, int32_t nDebugBits); // src: server.dll:0x3a6f00
void Server_VisBoxEntityText(void* pOverlay, CBaseEntity* pEnt, int32_t nOffset, const char* pszText, double flDuration, int32_t r, int32_t g, int32_t b, int32_t a); // src: server.dll:0x711620

// ---- CInfoVisibilityBox (schema server.dll.json: sizeof 0x458, 3 fields, base CPointEntity 0x440) ----
class CInfoVisibilityBox : public CPointEntity {
public:
    void UpdateOnRemove(); // server.dll:0x3cd070 (65 B)
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x3cd140 (165 B)

    int32_t m_nAlign440; // +0x440
    int32_t m_nMode;     // +0x444
    Vector m_vBoxSize;   // +0x448
    using ThisClass = CInfoVisibilityBox;
    CNetworkVar(bool, m_bEnabled);     // +0x454
};
static_assert(offsetof(CInfoVisibilityBox, m_nMode) == 0x444, "CInfoVisibilityBox::m_nMode");
static_assert(offsetof(CInfoVisibilityBox, m_vBoxSize) == 0x448, "CInfoVisibilityBox::m_vBoxSize");
static_assert(offsetof(CInfoVisibilityBox, m_bEnabled) == 0x454, "CInfoVisibilityBox::m_bEnabled");
static_assert(sizeof(CInfoVisibilityBox) == 0x458, "CInfoVisibilityBox size");
