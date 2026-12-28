#pragma once
// src: RTTI .?AVCEntityDebugGameSystem@@ (server vtable, 39 slots: a CAutoGameSystem); sizeof 0x2a8 (deleting destructor
//      server.dll:0x3ebbb0; CGameSystemReallocatingFactory server.dll:0x410490); str "EntityDebugGameSystem" @ 0x11f3f00.
// The per-entity debug overlay bits, m_debugOverlays of the public Source SDK CBaseEntity, live here in a hash table keyed by
// entity handle (destructor server.dll:0x3ebbf0; "Debug bits toggled on '%s' (class='%s', index='%d')").
#include <stddef.h>
#include "source2/debug_visualizer.h"   // ColorRGBA_t
#include "source2/entity_common.h"
#include "source2/entity_spawner.h"     // GetEntityRefEHandle
#include "source2/tier1/utlhashtable.h" // Mix32HashFunctor
#include "source2/tier1/utlmap.h"       // CUtlMap

// public Source SDK debugoverlay_shared.h names
enum : uint64_t {
    OVERLAY_TEXT_BIT = 0x00000001,
    OVERLAY_AUTOAIM_BIT = 0x00010000,
    OVERLAY_PROP_DEBUG = 0x200000000, // guess: value paired with the name by the prop_debug command, server.dll:0x708e60
};

#pragma pack(push, 4)
struct EntityDebugBitsNode_t {
    uint32_t m_nFlagsAndHash; // +0x00
    uint32_t m_nHandle;       // +0x04
    uint32_t m_nPadding08;    // +0x08 alignment inside the key/value pair
    uint64_t m_nBits;         // +0x0c (server.dll:0x3ec028)
};
#pragma pack(pop)
static_assert(sizeof(EntityDebugBitsNode_t) == 0x14, "EntityDebugBitsNode_t size");

// guess: name. The table and its lookup (the key is hashed inside).
struct EntityDebugBitsMap_t {
    int32_t Find(CEntityHandle hEntity) const; // src: server.dll:0x40feb0
    // public SDK tier1/utlhashtable.h CUtlHashtable. The entry of the key, made with the value when there is none.
    int32_t DoInsert(uint32_t nHandle, const uint64_t& nBits, uint32_t nHash, bool* pDidInsert); // src: server.dll:0x413100
    int32_t Insert(const CEntityInstance* pEntity, uint64_t nBits) {
        uint32_t nHandle = GetEntityRefEHandle(pEntity).m_Index;
        return DoInsert(nHandle, nBits, Mix32HashFunctor()(nHandle), nullptr);
    }
    int32_t DoLookup(uint32_t nHandle, uint32_t nHash) const;
    int32_t DoInsertUnconstructed(uint32_t nHash);
    void DoRealloc(int32_t nNewSize);
    void BumpEntry(uint32_t nIndex);
    int32_t DoRemove(uint32_t nHandle, uint32_t nHash); // src: server.dll:0x4152d0
    void RemoveAt(int32_t i) { DoRemove(m_pNodes[i].m_nHandle, m_pNodes[i].m_nFlagsAndHash & 0x3FFFFFFFu); }

    EntityDebugBitsNode_t* m_pNodes; // +0x00 (server.dll:0x3ebcde..0x3ebcf6)
    int32_t m_nTableSize;            // +0x08
    uint32_t m_nGrowSize;            // +0x0c
    int32_t m_nUsed;                 // +0x10
    uint32_t m_nMinSize;             // +0x14
    bool m_bSizeLocked;              // +0x18
};
static_assert(sizeof(EntityDebugBitsMap_t) == 0x20, "EntityDebugBitsMap_t size");

// guess: name and field names. Per-entity timed debug text entry stored in CEntityDebugGameSystem::m_EntityDebugText
// (server.dll:0x3ed5f0, 0x3ed880).
struct EntityDebugTextEntry_t {
    float m_flStartTime;  // +0x00 (server.dll:0x3ed6cc, 0x3eda50)
    float m_flDuration;   // +0x04 (server.dll:0x3ed6c1, 0x3eda56; -9999.0f = persistent)
    CUtlString m_sText;   // +0x08 (server.dll:0x3ed6d6, 0x3edaf2)
    ColorRGBA_t m_Color;  // +0x10 (server.dll:0x3eda72)
};
static_assert(sizeof(EntityDebugTextEntry_t) == 0x18, "EntityDebugTextEntry_t size");

class CEntityDebugGameSystem : public CAutoGameSystem {
public:
    // guess: names. Flips the bits of one entity in the given table.
    void ToggleBits(EntityDebugBitsMap_t& bits, CEntityInstance* pEntity, uint64_t nBits); // src: server.dll:0x3ebf40
    void AddBits(EntityDebugBitsMap_t& bits, CEntityInstance* pEntity, uint64_t nBits); // src: server.dll:0x3ebe60
    void PruneExpiredDebugText(float flFrameTime, float flCurTime); // src: server.dll:0x3ed5f0; guess: name
    void DrawEntityDebugText(float flFrameTime, float flCurTime);   // src: server.dll:0x3ed880; guess: name
    uint64_t GetDebugOverlayBits(const CEntityInstance* pEntity) const {
        CEntityHandle hEntity = GetEntityRefEHandle(pEntity);
        int32_t i = m_DebugOverlays.Find(hEntity);
        return i == -1 ? 0 : m_DebugOverlays.m_pNodes[i].m_nBits;
    }
    void ToggleDebugOverlayBits(CEntityInstance* pEntity, uint64_t nBits) { ToggleBits(m_DebugOverlays, pEntity, nBits); }

    uint8_t m_OpaqueState[0x210];         // +0x10 // RULE-EXCEPTION: filler-member, debug text state no reconstructed code reads yet
    EntityDebugBitsMap_t m_DebugOverlays; // +0x220 guess: name
    EntityDebugBitsMap_t m_Table240;      // +0x240 guess: same table type (destructor clears both alike)
    CUtlMap<CEntityHandle, CUtlVector<EntityDebugTextEntry_t>*, uint16_t> m_EntityDebugText; // +0x260 guess: name (server.dll:0x3ed5f0, 0x3ed880)
    CUtlVector<CUtlString> m_StickyTextNames; // +0x288 guess: name; "ENT TEXT STICKY NAMES" (server.dll:0x3efbb0)
    uint8_t m_OpaqueTail[0x8];            // +0x2a0 // RULE-EXCEPTION: filler-member, two fields
};
static_assert(offsetof(CEntityDebugGameSystem, m_DebugOverlays) == 0x220, "CEntityDebugGameSystem::m_DebugOverlays");
static_assert(offsetof(CEntityDebugGameSystem, m_EntityDebugText) == 0x260, "CEntityDebugGameSystem::m_EntityDebugText");
static_assert(sizeof(CEntityDebugGameSystem) == 0x2a8, "CEntityDebugGameSystem size");

extern CEntityDebugGameSystem* g_pEntityDebugGameSystem; // src: server.dll:0x125e678, client.dll:0x1131f90

class IDebugOverlay;
extern const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0; guess: name
extern void DebugOverlay_EntityText(IDebugOverlay* pOverlay, CBaseEntity* pEntity, int nLineOffset,
                                    const char* pszText, double flDuration, int r, int g, int b, int a); // src: server.dll:0x711620; guess: name
