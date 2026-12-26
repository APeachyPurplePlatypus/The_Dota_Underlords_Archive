#pragma once
// src: RTTI (.?AVC_EntityFlame@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EntityFlame, sizeof 1288, 4 fields)
// Canonical Source 2 C_EntityFlame header (reads client_entities.h, client_dac_worldparticles.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_dac_worldparticles.h"

extern void EntityFlame_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0
extern void EntityFlame_BaseEntityOnSpawned(C_BaseEntity* pEnt);      // src: client.dll:0x7c5380
extern void EntityFlame_BaseEntityOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0

class C_EntityFlame : public C_BaseEntity {
public:
    // inline constructor: schema class ops client.dll:0x304440
    C_EntityFlame() {
        m_bCheapEffect = false;
        m_hOldAttached = CBaseHandle();
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CBaseHandle m_hEntAttached;   // +0x04d8 (1240)
    uint32_t m_nAlign4DC;         // +0x04dc
    CDacWpParticleLink m_hEffect; // +0x04e0 (1248)
    CBaseHandle m_hOldAttached;   // +0x0500 (1280)
    bool m_bCheapEffect;          // +0x0504 (1284)
    uint8_t m_nAlign505[3];       // +0x0505..+0x0508

    void DestroyFlameEffect();    // src: client.dll:0x7f39c0
    void CreateFlameEffect();     // src: client.dll:0x7f3e10

    void UpdateOnRemove();        // src: client.dll:0x7f3df0
    void OnClientSpawned();       // src: client.dll:0x7f4270
    void OnDataChanged(int32_t nUpdateType); // vtable slot 86, src: client.dll:0x7f42a0
    void RemoveFlameEntity();     // src: client.dll:0x7f4390
};
static_assert(offsetof(C_EntityFlame, m_hEntAttached) == 0x4d8, "C_EntityFlame::m_hEntAttached");
static_assert(offsetof(C_EntityFlame, m_hEffect) == 0x4e0, "C_EntityFlame::m_hEffect");
static_assert(offsetof(C_EntityFlame, m_hOldAttached) == 0x500, "C_EntityFlame::m_hOldAttached");
static_assert(offsetof(C_EntityFlame, m_bCheapEffect) == 0x504, "C_EntityFlame::m_bCheapEffect");
static_assert(sizeof(C_EntityFlame) == 1288, "C_EntityFlame size");
