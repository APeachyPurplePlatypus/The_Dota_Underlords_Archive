#pragma once
// src: RTTI (.?AVCOrnamentProp@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: COrnamentProp 0xb00 [1 field], base CDynamicProp 0xaf8);
//      str ("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n");
//      imp (tier0.dll!Warning);
//      reads server_devtest.h, entity_class_init.h, and server_entities.h read-only.
// Standalone Source 2 server COrnamentProp header.

#include <stddef.h>
#include <stdint.h>

#include "server_devtest.h"
#include "entity_class_init.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning (0xc4c5d0)
}

struct COrnamentEntityByNameIter {
    COrnamentEntityByNameIter(CBaseEntity* pStart, const char* pszName, CBaseEntity* pSearchCtx,
                               CBaseEntity* pActivator, CBaseEntity* pCaller, void* pFilter, int32_t nFlags); // src: server.dll:0xb1c9d0
    CBaseEntity* Next(); // src: server.dll:0xb2a500

    void* m_pEntitySystem;    // +0x00
    void* m_pCurIdentity;     // +0x08
    const char* m_pszName;    // +0x10
    CBaseEntity* m_pSearch;   // +0x18
    CBaseEntity* m_pActivator;// +0x20
    CBaseEntity* m_pCaller;   // +0x28
    void* m_pFilter;          // +0x30
    uint64_t m_nSearchFlags;  // +0x38
};
static_assert(sizeof(COrnamentEntityByNameIter) == 0x40, "COrnamentEntityByNameIter size");

extern int32_t g_nBodyComponentSlotIndex; // src: server.dll:0x11ee720

void Server_OrnamentBaseUpdateOnRemove(CDynamicProp* pSelf); // src: server.dll:0x719700
void Server_OrnamentBaseActivate(CBaseEntity* pSelf, int nActivateType);        // src: server.dll:0x6f2ea0
void Server_OrnamentAttachToOwner(CBaseEntity* pSelf, CBaseEntity* pOwner, bool bFlag); // src: server.dll:0x3ac830

// ---- COrnamentProp (schema server.dll.json: sizeof 0xb00, 1 field, base CDynamicProp 0xaf8) ----
class COrnamentProp : public CDynamicProp {
public:
    virtual void UpdateNavObstacle(); // slot 268 (+0x860)

    void Spawn();    // server.dll:0x922850 (48 B)
    void DetachFromOwner(); // src: server.dll:0x922880; public Source SDK props.h
    void Activate(int nActivateType) override; // slot 9; server.dll:0x9229a0 (323 B)

    CUtlSymbolLarge m_initialOwner; // +0xaf8
};
static_assert(offsetof(COrnamentProp, m_initialOwner) == 0xaf8, "COrnamentProp::m_initialOwner");
static_assert(sizeof(COrnamentProp) == 0xb00, "COrnamentProp size");
