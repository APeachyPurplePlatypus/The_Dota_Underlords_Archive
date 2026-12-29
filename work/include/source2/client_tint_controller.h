#pragma once
// src: RTTI (.?AVC_TintController@@, .?AVC_BaseEntity@@ in client.dll:0x810990)
//      schema (work/schemas/client.dll.json C_TintController sizeof 1264, 0 fields)
// Canonical Source 2 C_TintController header (reads client_entities.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_entities.h"

struct TintedEntity_t {
    char m_szEntityName[120]; // +0x00 guess: name (passed as target name to CEntityTargetMatcher in client.dll:0x810d90)
    uint32_t m_clrTint;       // +0x78 guess: name (assigned to C_BaseModelEntity::m_ClientOverrideTint in client.dll:0x810d90)
};
static_assert(sizeof(TintedEntity_t) == 0x7c, "TintedEntity_t size");

struct CTintControllerThinkList {
    void SetNextClientThink(CBaseHandle hEnt, CUtlStringToken nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};
extern CTintControllerThinkList g_TintControllerThinkList;                         // src: client.dll:0x10bda30
extern void TintController_ClientThinkThunk();                                     // src: client.dll:0x08fbfc
extern void BaseModelEntity_UpdateClientOverrideTint(C_BaseModelEntity* pEntity);  // src: client.dll:0x5de1f0; guess: name

class C_TintController : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void ClientThink() override; // slot 126 (+0x3f0): client.dll:0x810d90

    CUtlVector<TintedEntity_t> m_vecTintedEntities; // +0x4d8..+0x4f0 (SDK vector: the inline constructor in the schema class ops client.dll:0x308920 zeroes count, memory and allocation count)

    ~C_TintController() override; // src: client.dll:0x810990
};
static_assert(offsetof(C_TintController, m_vecTintedEntities) == 1240, "C_TintController::m_vecTintedEntities");
static_assert(sizeof(C_TintController) == 1264, "C_TintController size");
