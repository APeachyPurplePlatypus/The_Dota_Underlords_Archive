// src: RTTI (.?AVCItemGeneric@@, .?AVCItem@@ in server.dll);
//      str ("CItemGeneric", "ItemGenericTouch" at server.dll:0x86eee2);
//      schema (work/schemas/server.dll.json: CItem 0x878, CItemGeneric 0x9e8).
// Reconstructed CItemGeneric::ItemGenericTouch (server.dll:0x871080, 142 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "include/w174_dac_entity_lookup.h"

class CItemGenericTriggerHelper;

class IItemPickupInterface {
public:
    virtual void OnPlayerPickupScript(CBaseEntity* pActivator); // slot 0 (+0x00)
};
static_assert(sizeof(IItemPickupInterface) == 0x08, "IItemPickupInterface size");

class CItem : public CBaseAnimating, public IItemPickupInterface {
public:
    virtual bool ItemSlot260();                                              // slot 260 (+0x820); server.dll:0x951f0 returns true; name unknown
    virtual CBaseEntity* Respawn();                                          // slot 261 (+0x828); src: guess - Source SDK CItem::Respawn
    virtual bool MyTouch(CBasePlayer* pPlayer);                              // slot 262 (+0x830); called by CItem::ItemTouch (server.dll:0x87394d)
    virtual void OnPickedUp(CBaseEntity* pPlayer, CBaseEntity* pActivator);  // slot 263 (+0x838); server.dll:0x873760
    virtual void OnRespawned();                                              // slot 264 (+0x840); src: guess - server.dll:0x872d60
    virtual void FirePlayerPickup(CBaseEntity* pOther);                      // slot 265 (+0x848); server.dll:0x873cd0
    virtual void OnTriggerTouch(CBaseEntity* pOther);                        // slot 266 (+0x850); src: guess - server.dll:0x870e00
    virtual void OnGenericItemTimeout();                                     // slot 267 (+0x858); src: guess - server.dll:0x95180
    virtual void PickupBy(CBaseEntity* pOther);                              // slot 268 (+0x860); src: guess - server.dll:0x871840

    CEntityOutput m_OnPlayerTouch;      // +0x7a8
    uint64_t m_bActivateWhenAtRest;     // +0x7d0
    CEntityOutput m_OnCacheInteraction; // +0x7d8
    CEntityOutput m_OnPlayerPickup;     // +0x800
    CEntityOutput m_OnPlayerPulled;     // +0x828
    Vector m_vOriginalSpawnOrigin;      // +0x850
    QAngle m_vOriginalSpawnAngles;      // +0x85c
    bool m_bPhysStartAsleep;            // +0x868
    uint8_t m_bPhysStartAsleepRest[7];  // +0x869
    uint64_t m_nItemRuntimeFlags;       // +0x870
};
static_assert(sizeof(CItem) == 0x878, "CItem size");

class CItemGeneric : public CItem {
public:
    bool CanBePickedUpBy(CBaseEntity* pOther);  // src: guess - server.dll:0x871520
    bool AllowPickupBy(CBaseEntity* pOther);    // src: guess - server.dll:0x871640
    void ItemGenericTouch(CBaseEntity* pOther); // src: str - server.dll:0x871080

    uint64_t m_hAmbientSound;             // +0x878
    bool m_bHasTriggerRadius;             // +0x880
    bool m_bHasPickupRadius;              // +0x881
    uint8_t m_bRadiusAlign[2];            // +0x882
    float m_flPickupRadiusSqr;            // +0x884
    float m_flTriggerRadiusSqr;           // +0x888
    float m_flLastPickupCheck;            // +0x88c
    bool m_bPlayerCounterListenerAdded;   // +0x890
    bool m_bPlayerInTriggerRadius;        // +0x891
    uint8_t m_bTriggerAlign[6];           // +0x892
    uint64_t m_hSpawnParticleEffect;      // +0x898
    void* m_pAmbientSoundEffect;          // +0x8a0
    uint64_t m_bAutoStartAmbientSound;    // +0x8a8
    void* m_pSpawnScriptFunction;         // +0x8b0
    uint64_t m_hPickupParticleEffect;     // +0x8b8
    void* m_pPickupSoundEffect;           // +0x8c0
    void* m_pPickupScriptFunction;        // +0x8c8
    uint64_t m_hTimeoutParticleEffect;    // +0x8d0
    void* m_pTimeoutSoundEffect;          // +0x8d8
    void* m_pTimeoutScriptFunction;       // +0x8e0
    void* m_pPickupFilterName;            // +0x8e8
    uint64_t m_hPickupFilter;             // +0x8f0
    CEntityOutput m_OnPickup;             // +0x8f8
    CEntityOutput m_OnTimeout;            // +0x920
    CEntityOutput m_OnTriggerStartTouch;  // +0x948
    CEntityOutput m_OnTriggerTouch;       // +0x970
    CEntityOutput m_OnTriggerEndTouch;    // +0x998
    void* m_pAllowPickupScriptFunction;   // +0x9c0
    float m_flPickupRadius;               // +0x9c8
    float m_flTriggerRadius;              // +0x9cc
    void* m_pTriggerSoundEffect;          // +0x9d0
    bool m_bGlowWhenInTrigger;            // +0x9d8
    uint8_t m_glowColor[4];               // +0x9d9
    bool m_bUseable;                      // +0x9dd
    uint8_t m_bUseableAlign[2];           // +0x9de
    CHandle<CItemGenericTriggerHelper> m_hTriggerHelper; // +0x9e0
};
static_assert(offsetof(CItemGeneric, m_hTriggerHelper) == 0x9e0, "CItemGeneric::m_hTriggerHelper");
static_assert(sizeof(CItemGeneric) == 0x9e8, "CItemGeneric size");

// server.dll:0x871080 (142 B)
void CItemGeneric::ItemGenericTouch(CBaseEntity* pOther) {
    if (EntityFromHandle(m_hTriggerHelper) != nullptr) {
        return;
    }
    if (!CanBePickedUpBy(pOther)) {
        return;
    }
    if (!AllowPickupBy(pOther)) {
        return;
    }
    PickupBy(pOther);
}
