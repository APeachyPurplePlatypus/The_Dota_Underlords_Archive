#pragma once
// src: RTTI (.?AVCGunTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CGunTarget 0x6e8 [3 fields], base CBaseToggle 0x6b8);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_trigger.h and server_entities.h read-only.
// Standalone Source 2 server CGunTarget header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

class CGunTarget;

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600
// src: guess - server.dll:0x704540 applies additional spawn keys after SetModel (twin of client.dll:0x600320).
void ApplyModelSecondaryKeyValues(CBaseModelEntity* pEntity, const CEntityKeyValues* pKeyValues);


// ---- CGunTarget (schema server.dll.json: sizeof 0x6e8, 3 fields, base CBaseToggle) ----
class CGunTarget : public CBaseToggle {
public:
    Vector BodyTarget();                                   // server.dll:0x435b40 (63 B)
    int32_t OnTakeDamage(const CTakeDamageInfo& info);     // server.dll:0x866380 (248 B)
    // public Source SDK guntarget.cpp
    void Start(); // server.dll:0x865dd0
    void Next();  // server.dll:0x865ff0
    void Wait();  // server.dll:0x866150
    void Stop();  // server.dll:0x8662a0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x865a40

    bool m_on;                    // +0x6b8 (data description FIELD_BOOLEAN, size 1)
    CBaseHandle m_hTargetEnt;     // +0x6bc
    CEntityOutput m_OnDeath;      // +0x6c0..+0x6e8
};
static_assert(offsetof(CGunTarget, m_on) == 0x6b8, "CGunTarget::m_on");
static_assert(offsetof(CGunTarget, m_hTargetEnt) == 0x6bc, "CGunTarget::m_hTargetEnt");
static_assert(offsetof(CGunTarget, m_OnDeath) == 0x6c0, "CGunTarget::m_OnDeath");
static_assert(sizeof(CGunTarget) == 0x6e8, "CGunTarget size");
