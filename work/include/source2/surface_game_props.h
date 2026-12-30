#pragma once
// src: public Source SDK 2013 vphysics_interface.h (surfacedata_t, surfacegameprops_t), adapted to this build:
//      CGameMovement::CheckParameters (server.dll:0x852120) and CheckJumpButton (0x8555a0) read the game properties of a
//      surface from a table of 24-byte entries, indexed by the surface's own number.

#include <stddef.h>

#include "tier1_containers.h"

struct surfacegameprops_t {
    float maxSpeedFactor; // +0x00 (CheckParameters server.dll:0x8521cf, client.dll:0x8580dc)
    float jumpFactor;     // +0x04 (CheckJumpButton server.dll:0x8557fa, client.dll:0x85b4ea)
    // RULE-EXCEPTION: filler-member, 8 bytes no recorded function reads
    unsigned char m_Unknown08[8];
    CUtlStringToken m_MaterialToken; // +0x10 guess: name; CBaseEntity::VPhysicsCollision compares it with one token (server.dll:0x7d733b)
    char material; // +0x14 (CategorizeGroundSurface server.dll:0x851dc0, client.dll:0x857cd0)
};
static_assert(sizeof(surfacegameprops_t) == 0x18, "surfacegameprops_t size");

struct surfacedata_t {
    void* m_pUnknown00;    // +0x00
    unsigned int m_nSurfaceProps;  // +0x08 (CategorizeGroundSurface copies it to m_surfaceProps)
    int m_nUnknown0c;      // +0x0c
    int m_nGamePropsIndex; // +0x10 // guess: name
    // RULE-EXCEPTION: filler-member, 20 bytes no recorded function reads
    unsigned char m_Unknown14[0x14];
    float m_flFriction;    // +0x28 (CategorizeGroundSurface copies it to m_surfaceFriction; public SDK physics.friction)
    // RULE-EXCEPTION: filler-member, 108 bytes no recorded function reads
    unsigned char m_Unknown2c[0x6c];
    float m_flWorldImpactVolume; // +0x98 guess: name; CWorld::VPhysicsCollision scales the impact sound with it (server.dll:0x796525)
};
static_assert(offsetof(surfacedata_t, m_flWorldImpactVolume) == 0x98, "surfacedata_t::m_flWorldImpactVolume");
static_assert(offsetof(surfacedata_t, m_nGamePropsIndex) == 0x10, "surfacedata_t::m_nGamePropsIndex");

// src: server.dll:0xbce930 (non-virtual base destructor resetting vtable and unlinking from global list);
//      size 0x20 inferred from CSurfaceGamePropsTable::m_vecProps at +0x20 and operator delete(this, 0x38).
// guess: class and member names.
class CSurfaceGamePropsBase {
public:
    virtual void BaseSlot0() {}
    ~CSurfaceGamePropsBase(); // src: server.dll:0xbce930

    void* m_pNext;        // +0x08
    void* m_pUnk10;       // +0x10
    void* m_pUnk18;       // +0x18
};
static_assert(sizeof(CSurfaceGamePropsBase) == 0x20, "CSurfaceGamePropsBase size");

// guess: class name. The object that owns the table of game properties.
class CSurfaceGamePropsTable : public CSurfaceGamePropsBase {
public:
    CUtlVector<surfacegameprops_t> m_vecProps; // +0x20 (m_pMemory at +0x28)
};
static_assert(offsetof(CSurfaceGamePropsTable, m_vecProps) == 0x20, "CSurfaceGamePropsTable::m_vecProps");
static_assert(sizeof(CSurfaceGamePropsTable) == 0x38, "CSurfaceGamePropsTable size");

extern CSurfaceGamePropsTable* g_pSurfaceGameProps; // src: client.dll:0x118d650, server.dll:0x12b3820 // guess: name

inline const surfacegameprops_t& GetSurfaceGameProps(const surfacedata_t* pSurface)
{
    return g_pSurfaceGameProps->m_vecProps[pSurface->m_nGamePropsIndex];
}
