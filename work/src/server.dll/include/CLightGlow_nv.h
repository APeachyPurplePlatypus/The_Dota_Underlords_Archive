#pragma once
// src: RTTI CLightGlow; schema CLightGlow (server.dll.json: sizeof 0x658, base CBaseModelEntity 0x638)
// m_nMaxDist / m_nOuterMaxDist are networked variables (networkvar.h); the shared server_light_glow.h declares them
// as plain fields (frozen), so this TU declares the class itself.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp tier0.dll!Warning
void FUN_007d06f0(CBaseEntity* pEnt, int nActivateType); // src: server.dll:0x7d06f0 (CBaseEntity vtable slot 9 body, called as the base Activate)
void FUN_00806810(CCollisionProperty* pCollision);       // src: server.dll:0x806810 (collision-property update; name unknown)

#define LIGHTGLOW_MAXDIST_BITS 16                                         // src: Source lightglow max-distance network bits
#define LIGHTGLOW_MAXDIST_MAX_VALUE ((1 << LIGHTGLOW_MAXDIST_BITS) - 1)
#define LIGHTGLOW_OUTERMAXDIST_BITS 16
#define LIGHTGLOW_OUTERMAXDIST_MAX_VALUE ((1 << LIGHTGLOW_OUTERMAXDIST_BITS) - 1)

class CLightGlow : public CBaseModelEntity {
public:
    typedef CLightGlow ThisClass;
    void Activate(int nActivateType); // vtable slot 9 (+0x48)

    uint32_t m_nHorizontalSize;           // src: schema +0x638
    uint32_t m_nVerticalSize;             // src: schema +0x63c
    uint32_t m_nMinDist;                  // src: schema +0x640
    CNetworkVar(uint32_t, m_nMaxDist);    // src: schema +0x644
    CNetworkVar(uint32_t, m_nOuterMaxDist); // src: schema +0x648
};
static_assert(offsetof(CLightGlow, m_nMaxDist) == 0x644, "CLightGlow::m_nMaxDist");
static_assert(offsetof(CLightGlow, m_nOuterMaxDist) == 0x648, "CLightGlow::m_nOuterMaxDist");
