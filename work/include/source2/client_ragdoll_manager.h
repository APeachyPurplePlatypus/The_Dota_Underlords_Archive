#pragma once
// src: RTTI (.?AVC_RagdollManager@@ in client.dll:0x7ff820)
//      schema (work/schemas/client.dll.json C_RagdollManager sizeof 1248, m_iCurrentMaxRagdollCount @ 0x4d8)
// Canonical Source 2 C_RagdollManager header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CRagdollLRUManager {
    uint8_t m_Opaque00[0x68]; // +0x00..+0x68 // RULE-EXCEPTION: filler-member, opaque ragdoll LRU prefix before m_nMaxRagdollCount (+0x68)
    int32_t m_nMaxRagdollCount; // +0x68
};
static_assert(offsetof(CRagdollLRUManager, m_nMaxRagdollCount) == 0x68, "m_nMaxRagdollCount");

extern CRagdollLRUManager* g_pRagdollLRUManager; // src: client.dll:0x109e8b8
extern void BaseEntity_OnDataChanged(C_BaseEntity* pEnt, int32_t updateType); // src: client.dll:0x7ca2b0

class C_RagdollManager : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    int8_t m_iCurrentMaxRagdollCount = -1; // +0x4d8 (inline constructor: schema class ops client.dll:0x7ff850)

    void OnDataChanged(int32_t updateType); // src: client.dll:0x7ff820
};
static_assert(offsetof(C_RagdollManager, m_iCurrentMaxRagdollCount) == 0x4d8, "m_iCurrentMaxRagdollCount");
static_assert(sizeof(C_RagdollManager) == 1248, "C_RagdollManager size");
