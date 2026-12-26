#pragma once
// src: RTTI .?AVCRagdollLowViolenceManager@@ (39 slots: a CAutoGameSystem); public Source SDK game/shared/ragdoll_shared.h.
#include "entity_common.h"

// guess: name; the message of game system slot 18, with the map name at +0x08 (server.dll:0x92de60)
struct EventLevelInit_t {
    void* m_pUnknown;        // +0x00 guess: not read here
    const char* m_pszMapName; // +0x08
};

class CRagdollLowViolenceManager : public CAutoGameSystem {
public:
    void SetLowViolence(const EventLevelInit_t* pMessage); // server.dll:0x92de60 (292 B, slot 18)

    bool m_bUnknown10;   // +0x10 guess: not read here
    bool m_bLowViolence; // +0x11
};
static_assert(offsetof(CRagdollLowViolenceManager, m_bLowViolence) == 0x11, "CRagdollLowViolenceManager::m_bLowViolence");
