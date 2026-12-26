#pragma once
// src: RTTI (.?AVCRagdollManager@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CRagdollManager 0x450 [3 fields], base CBaseEntity 0x440);
//      str ("max ragdoll count: %d");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h and server_entities.h read-only.
// Standalone Source 2 server CRagdollManager header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "ragdoll_shared.h"

struct inputdata_t;

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

// ---- CRagdollManager (schema server.dll.json: sizeof 0x450, 3 fields, base CBaseEntity) ----
class CRagdollManager : public CBaseEntity {
public:
    typedef CRagdollManager ThisClass;

    void Activate(int nActivateType) override; // slot 9, server.dll:0x92dbd0
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x92dcd0 (173 B)
    void InputSetMaxRagdollCount(inputdata_t& inputdata); // server.dll:0x92dc50; data description server.dll:0x7fa86
    // public Source SDK ragdoll_manager.cpp
    void UpdateCurrentMaxRagDollCount() {
        m_iCurrentMaxRagdollCount = m_iMaxRagdollCount;
        g_pRagdollLRU->SetMaxRagdollCount(m_iCurrentMaxRagdollCount);
    }

    CNetworkVar(int8_t, m_iCurrentMaxRagdollCount); // +0x440
    int32_t m_iMaxRagdollCount;                     // +0x444
    bool m_bSaveImportant;                          // +0x448
};
static_assert(offsetof(CRagdollManager, m_iCurrentMaxRagdollCount) == 0x440, "CRagdollManager::m_iCurrentMaxRagdollCount");
static_assert(offsetof(CRagdollManager, m_iMaxRagdollCount) == 0x444, "CRagdollManager::m_iMaxRagdollCount");
static_assert(offsetof(CRagdollManager, m_bSaveImportant) == 0x448, "CRagdollManager::m_bSaveImportant");
static_assert(sizeof(CRagdollManager) == 0x450, "CRagdollManager size");
