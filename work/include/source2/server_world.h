#pragma once
// src: RTTI (.?AVCWorld@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CWorld 0x638 [0 fields]);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h & tier0_memalloc.h read-only.
// Standalone Source 2 server CWorld engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier0_memalloc.h"

class IWorldDecalLookup {
public:
    virtual int32_t GetDecalIndex(const char* pszName); // slot 0 (+0x00)
};

class CBasePlayer;

class IWorldBroadcastFilter {
public:
    virtual void FilterSlot0(); // slot 0 (+0x00)
};

struct CWorldRecipientMem {
    ~CWorldRecipientMem() {
        if ((m_nGrowSize & 0xC0000000) == 0 && m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
        }
    }

    int32_t* m_pMemory;       // +0x00 (+0x18)
    int32_t m_nAllocCount;    // +0x08 (+0x20)
    uint32_t m_nGrowSize;     // +0x0c (+0x24)
    int32_t m_aInline[33];    // +0x10 (+0x28..+0xac)
};

struct CWorldRecipientVec {
    ~CWorldRecipientVec() {
        m_nCount = 0;
        if (m_Memory.m_nAllocCount >= 0 && m_Memory.m_pMemory != m_Memory.m_aInline) {
            if (m_Memory.m_pMemory && (m_Memory.m_nGrowSize & 0xC0000000) == 0) {
                g_pMemAlloc->Free(m_Memory.m_pMemory);
            }
            m_Memory.m_pMemory = m_Memory.m_aInline;
            m_Memory.m_nAllocCount = 33;
            m_Memory.m_nGrowSize = (m_Memory.m_nGrowSize & 0x3FFFFFFF) | 0x80000000u;
        }
    }

    int32_t m_nCount;            // +0x00 (+0x10)
    CWorldRecipientMem m_Memory; // +0x08 (+0x18..+0xb0)
};

class CRecipientFilter : public IWorldBroadcastFilter {
public:
    CRecipientFilter(); // src: server.dll:0x3c7050
    ~CRecipientFilter() {}

    // src: public Source SDK game/server/recipientfilter.h; server.dll:0x766d90. guess: the parameter type
    void AddRecipient(const CBasePlayer* pPlayer);
    void AddPlayersOfTeam(int nTeam); // guess: name; server.dll:0x766f00

    uint8_t m_Opaque08[0x08];       // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque recipient filter flags between vtable and recipient vector
    CWorldRecipientVec m_Recipients; // +0x10..+0xb0
    uint8_t m_OpaqueB0[0x10];       // +0xb0..+0xc0 // RULE-EXCEPTION: filler-member, opaque recipient filter tail to match stack frame 0xf0
};
static_assert(offsetof(CRecipientFilter, m_Recipients) == 0x10, "CRecipientFilter::m_Recipients");
static_assert(sizeof(CRecipientFilter) == 0xc0, "CRecipientFilter size");

class IWorldTempEntsSystem {
public:
    virtual void Te0(); virtual void Te1(); virtual void Te2(); virtual void Te3();
    virtual void Te4(); virtual void Te5(); virtual void Te6(); virtual void Te7();
    virtual void Te8(); virtual void Te9(); virtual void Te10(); virtual void Te11();
    virtual void Te12(); virtual void Te13(); virtual void Te14(); virtual void Te15();
    virtual void Te16(); virtual void Te17(); virtual void Te18(); virtual void Te19();
    virtual void Te20(); virtual void Te21();
    virtual void WorldDecal(CRecipientFilter* pFilter, float flDelay, const Vector* pPos, const Vector* pStart, int32_t nIndex); // slot 22 (+0xb0)
};

struct CWorldDecalTrace {
    Vector m_vecStart;   // +0x00
    Vector m_vecEndPos;  // +0x0c
    Vector m_vecField18; // +0x18
    Vector m_vecNormal;  // +0x24
};
static_assert(offsetof(CWorldDecalTrace, m_vecEndPos) == 0x0c, "CWorldDecalTrace::m_vecEndPos");
static_assert(offsetof(CWorldDecalTrace, m_vecNormal) == 0x24, "CWorldDecalTrace::m_vecNormal");

extern IWorldDecalLookup* g_pWorldDecalLookup;    // src: server.dll:0x1195170
extern IWorldTempEntsSystem g_WorldTempEnts;      // src: server.dll:0x11faf98

// ---- CWorld (schema server.dll.json: sizeof 0x638, 0 fields, inherits CBaseModelEntity / CBaseEntity) ----
class CWorld : public CBaseModelEntity {
public:
    void DecalTrace(CWorldDecalTrace* pTrace, const char* pszDecalName); // server.dll:0x7963c0 (252 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x796610 (279 B); public Source SDK world.cpp
    void VPhysicsCollision(int index, struct gamevcollisionevent_t* pEvent) override; // slot 61, server.dll:0x7964c0
};
static_assert(sizeof(CWorld) == 0x638, "CWorld size");
