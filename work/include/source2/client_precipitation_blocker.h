#pragma once
// src: RTTI (.?AVC_PrecipitationBlocker@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PrecipitationBlocker, sizeof 1768, 0 fields)
// Canonical Source 2 C_PrecipitationBlocker header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_PrecipitationBlocker;

struct CPrecipitationBlockerList {
    int32_t m_Size;                      // +0x00 (client.dll:0x115fb48)
    uint32_t m_nAlign04;                 // +0x04
    C_PrecipitationBlocker** m_pElems;   // +0x08 (client.dll:0x115fb50)
};

class IPrecipBlockerGlowManager {
public:
    virtual void v00();
    virtual void v01();
    virtual void UnregisterGlowObject(CBaseHandle hEnt); // slot 2 (+0x10)
};

extern CPrecipitationBlockerList g_PrecipitationBlockers; // src: client.dll:0x115fb48
extern IPrecipBlockerGlowManager* g_pPrecipGlowManager;   // src: client.dll:0x10ab850

extern void PrecipBlocker_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void PrecipBlocker_BaseUpdateOnRemove(C_BaseEntity* pEnt);                     // src: client.dll:0x7c56c0

class C_PrecipitationBlocker : public C_BaseModelEntity {
public:
    ~C_PrecipitationBlocker() override;      // src: client.dll:0x8bd610
    void UpdateOnRemove();                   // src: client.dll:0x5ffa10
    void OnDataChanged(int32_t nUpdateType); // src: client.dll:0x5ffbf0
};
static_assert(sizeof(C_PrecipitationBlocker) == 1768, "C_PrecipitationBlocker size");
