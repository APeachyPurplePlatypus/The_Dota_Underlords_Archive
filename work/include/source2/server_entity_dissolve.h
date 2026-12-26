#pragma once
// src: RTTI .?AVCEntityDissolve@@; schema work/schemas/server.dll.json (0x668 bytes, base CBaseModelEntity); data description
//      server.dll:0x819d30 (member and think function names); public Source SDK game/server/EntityDissolve.h.
#include "server_entities.h"

// src: public Source SDK shareddefs.h (dissolve types); the numbers are those the shipped code compares
enum {
    ENTITY_DISSOLVE_NORMAL = 0,
    ENTITY_DISSOLVE_ELECTRICAL = 1,
    ENTITY_DISSOLVE_ELECTRICAL_LIGHT = 2,
    ENTITY_DISSOLVE_CORE = 3,
};

class CEntityDissolve : public CBaseModelEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x81a6a0
    void DissolveThink();    // server.dll:0x81b100
    void ElectrocuteThink(); // server.dll:0x81b550

    float m_flStartTime;           // +0x638
    float m_flFadeInStart;         // +0x63c
    float m_flFadeInLength;        // +0x640
    float m_flFadeOutModelStart;   // +0x644
    float m_flFadeOutModelLength;  // +0x648
    float m_flFadeOutStart;        // +0x64c
    float m_flFadeOutLength;       // +0x650
    int32_t m_nDissolveType;       // +0x654
    Vector m_vDissolverOrigin;     // +0x658
    uint32_t m_nMagnitude;         // +0x664
};
static_assert(offsetof(CEntityDissolve, m_flStartTime) == 0x638, "CEntityDissolve::m_flStartTime");
static_assert(offsetof(CEntityDissolve, m_nMagnitude) == 0x664, "CEntityDissolve::m_nMagnitude");
static_assert(sizeof(CEntityDissolve) == 0x668, "CEntityDissolve size");
