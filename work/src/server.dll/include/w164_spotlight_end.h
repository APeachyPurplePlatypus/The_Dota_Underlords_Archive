#pragma once
// src: RTTI CSpotlightEnd; schema (work/schemas/server.dll.json: CSpotlightEnd 0x658 [4 fields], base CBaseModelEntity 0x638)
// Own declaration with the networked light scale as a CNetworkVarBase wrapper (w145_netvar.h); the shared
// server_spotlight_end.h (frozen) declares it as a plain float.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"

class CSpotlightEnd : public CBaseModelEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // vtable slot 7 (server.dll:0x965970)

    CNetworkVarBase<float, CSpotlightEnd, 0x638> m_flLightScale; // +0x638
    CNetworkVarBase<float, CSpotlightEnd, 0x63c> m_Radius;       // +0x63c
    Vector m_vSpotlightDir;                                      // +0x640
    Vector m_vSpotlightOrg;                                      // +0x64c
};
static_assert(offsetof(CSpotlightEnd, m_flLightScale) == 0x638, "CSpotlightEnd::m_flLightScale");
static_assert(offsetof(CSpotlightEnd, m_vSpotlightOrg) == 0x64c, "CSpotlightEnd::m_vSpotlightOrg");
static_assert(sizeof(CSpotlightEnd) == 0x658, "CSpotlightEnd size");

// CBaseEntity::SetMoveType(MoveType_t, MoveCollide_t): compares and stores m_MoveType (+0x20d) / m_MoveCollide (+0x20c).
void FUN_007d8f10(CBaseEntity* pEntity, uint8_t nMoveType, uint8_t nMoveCollide); // src: server.dll:0x7d8f10
