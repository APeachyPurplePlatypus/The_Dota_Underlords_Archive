#pragma once
// src: RTTI (.?AVCItem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CItem 0x878, 8 fields, base CBaseAnimating 0x7a0 + IItemPickupInterface);
//      own copy of the CItem declaration of work/include/source2/server_item_generic.h: there
//      m_bActivateWhenAtRest is typed uint64_t, but server.dll:0x873490 tests and clears it as a byte.
//      Reads server_entities.h read-only (shared header is frozen).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class IItemPickupInterface {
public:
    virtual void OnPlayerPickupScript(CBaseEntity* pActivator); // slot 0 (+0x00)
};

class CItem : public CBaseAnimating, public IItemPickupInterface {
public:
    CEntityOutput m_OnPlayerTouch;      // +0x7a8
    bool m_bActivateWhenAtRest;         // +0x7d0
    CEntityOutput m_OnCacheInteraction; // +0x7d8
    CEntityOutput m_OnPlayerPickup;     // +0x800
    CEntityOutput m_OnPlayerPulled;     // +0x828
    Vector m_vOriginalSpawnOrigin;      // +0x850
    QAngle m_vOriginalSpawnAngles;      // +0x85c
    uint8_t m_bPhysStartAsleep[16];     // +0x868 (schema: uint8_t[16])
};
static_assert(offsetof(CItem, m_OnPlayerTouch) == 0x7a8, "CItem::m_OnPlayerTouch");
static_assert(offsetof(CItem, m_bActivateWhenAtRest) == 0x7d0, "CItem::m_bActivateWhenAtRest");
static_assert(offsetof(CItem, m_OnPlayerPulled) == 0x828, "CItem::m_OnPlayerPulled");
static_assert(sizeof(CItem) == 0x878, "CItem size");
