#pragma once
// src: RTTI (.?AVCItemGeneric@@, .?AVCItem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CItem 0x878 [8 fields], CItemGeneric 0x9e8 [33 fields], base CBaseAnimating 0x7a0 + pickup interface);
//      reads server_entities.h read-only.
// Standalone Source 2 server CItem / CItemGeneric header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "snd_op_event_guid.h"

class ISchemaSystemTypeScope; // schemasystem/schemasystem.h
class CItemGeneric;
class CItemGenericTriggerHelper;

class IItemGenericGameRules {
public:
    virtual void Gr0(); virtual void Gr1(); virtual void Gr2(); virtual void Gr3();
    virtual void Gr4(); virtual void Gr5(); virtual void Gr6(); virtual void Gr7();
    virtual void Gr8(); virtual void Gr9(); virtual void Gr10(); virtual void Gr11();
    virtual void Gr12(); virtual void Gr13(); virtual void Gr14(); virtual void Gr15();
    virtual void Gr16(); virtual void Gr17(); virtual void Gr18(); virtual void Gr19();
    virtual void Gr20(); virtual void Gr21(); virtual void Gr22(); virtual void Gr23();
    virtual void Gr24(); virtual void Gr25(); virtual void Gr26(); virtual void Gr27();
    virtual void Gr28(); virtual void Gr29(); virtual void Gr30(); virtual void Gr31();
    virtual void Gr32(); virtual void Gr33(); virtual void Gr34(); virtual void Gr35();
    virtual void Gr36(); virtual void Gr37(); virtual void Gr38(); virtual void Gr39();
    virtual void Gr40(); virtual void Gr41(); virtual void Gr42(); virtual void Gr43();
    virtual void Gr44(); virtual void Gr45(); virtual void Gr46(); virtual void Gr47();
    virtual void Gr48(); virtual void Gr49(); virtual void Gr50(); virtual void Gr51();
    virtual void Gr52(); virtual void Gr53(); virtual void Gr54(); virtual void Gr55();
    virtual void Gr56(); virtual void Gr57(); virtual void Gr58(); virtual void Gr59();
    virtual void Gr60(); virtual void Gr61(); virtual void Gr62(); virtual void Gr63();
    virtual void Gr64(); virtual void Gr65(); virtual void Gr66(); virtual void Gr67();
    virtual void Gr68(); virtual void Gr69(); virtual void Gr70(); virtual void Gr71();
    virtual void Gr72(); virtual void Gr73(); virtual void Gr74(); virtual void Gr75();
    virtual void Gr76(); virtual void Gr77(); virtual void Gr78(); virtual void Gr79();
    virtual void Gr80(); virtual void Gr81(); virtual void Gr82(); virtual void Gr83();
    virtual void Gr84(); virtual void Gr85(); virtual void Gr86(); virtual void Gr87();
    virtual void Gr88(); virtual void Gr89(); virtual void Gr90(); virtual void Gr91();
    virtual void Gr92(); virtual void Gr93(); virtual void Gr94(); virtual void Gr95();
    virtual void Gr96();
    virtual void PlayerGotItem(CBaseEntity* pPlayer, CBaseEntity* pItem); // slot 97 (+0x308)
    virtual int32_t ItemShouldRespawn(CBaseEntity* pItem);                // slot 98 (+0x310)
};

extern IItemGenericGameRules* g_pItemGenericGameRules; // src: server.dll:0x12b5fc0
extern void* g_pItemGenericRemoveMgr;                  // src: server.dll:0x12538a0

struct CThinkContextHash {
    uint32_t m_nHash;
};

void Server_ItemSetThink(CBaseEntity* pSelf, void* pfnThink, float flTime, CThinkContextHash hContext, void* pUnused); // src: server.dll:0x3a5850
void Server_ItemRemoveEntity(void* pMgr, CBaseEntity* pEntity);                                                    // src: server.dll:0xb2b7e0

// src: guess - retain the script pickup extension on the secondary physics pickup interface.
class IItemPickupInterface : public CDefaultPlayerPickupVPhysics {
public:
    virtual void OnPlayerPickupScript(CBaseEntity* pActivator);
};
static_assert(sizeof(IItemPickupInterface) == 0x08, "IItemPickupInterface size");

struct datamap_t;
// ---- CItem (schema server.dll.json: sizeof 0x878, 8 fields, base CBaseAnimating 0x7a0 + IItemPickupInterface 0x08) ----
class CItem : public CBaseAnimating, public IItemPickupInterface {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11a7058 (the map the recorded data description of CItem fills; named by its entity class info)
    uint32_t GetHierarchyTransmitFlags() override; // slot 18 (+0x90): server.dll:0x86ede0 (Source SDK CItem::ObjectCaps)

    virtual bool ItemSlot260();                                             // slot 260 (+0x820); server.dll:0x951f0 returns true; name unknown
    virtual void Materialize();                                             // slot 261 (+0x828); server.dll:0x873c00; public Source SDK CItem::Materialize
    virtual bool MyTouch(CBasePlayer* pPlayer);                             // slot 262 (+0x830); called by ItemTouch (server.dll:0x87394d); public Source SDK CItem::MyTouch
    virtual void OnPickedUp(CBaseEntity* pPlayer, CBaseEntity* pActivator); // slot 263 (+0x838); server.dll:0x873760
    virtual bool CreateItemVPhysicsObject();                                // slot 264 (+0x840); server.dll:0x872d60, called first by Materialize; public Source SDK
    virtual void FirePlayerPickup(CBaseEntity* pOther);                     // slot 265 (+0x848); server.dll:0x873cd0
    virtual void SetPickupTouch();                                          // slot 266 (+0x850); server.dll:0x873370 sets the touch function; guess: name as in CBaseCombatWeapon
    virtual void OnGenericItemTimeout();                                    // slot 267 (+0x858); server.dll:0x95180; guess: name
    virtual void PickupBy(CBaseEntity* pOther);                             // slot 268 (+0x860); server.dll:0x871840; guess: name

    void OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason) override; // secondary slot 2, server.dll:0x873d70
    void ItemTouch(CBaseEntity* pOther);                                    // server.dll:0x873850; public Source SDK item_world.cpp

    CEntityOutput m_OnPlayerTouch;      // +0x7a8
    uint64_t m_bActivateWhenAtRest;     // +0x7d0
    CEntityOutput m_OnCacheInteraction; // +0x7d8
    CEntityOutput m_OnPlayerPickup;     // +0x800
    CEntityOutput m_OnPlayerPulled;     // +0x828
    Vector m_vOriginalSpawnOrigin;      // +0x850
    QAngle m_vOriginalSpawnAngles;      // +0x85c
    bool m_bPhysStartAsleep;            // +0x868
    uint8_t m_nPhysSleepRest[7];        // +0x869
    void* m_pConstraint;               // +0x870, passed to DestroyConstraint
};
static_assert(offsetof(CItem, m_OnPlayerTouch) == 0x7a8, "CItem::m_OnPlayerTouch");
static_assert(offsetof(CItem, m_OnPlayerPickup) == 0x800, "CItem::m_OnPlayerPickup");
static_assert(offsetof(CItem, m_OnPlayerPulled) == 0x828, "CItem::m_OnPlayerPulled");
static_assert(sizeof(CItem) == 0x878, "CItem size");

// ---- CItemGeneric (schema server.dll.json: sizeof 0x9e8, 33 fields, base CItem 0x878) ----
class CItemGeneric : public CItem {
public:
    CItemGeneric(); // server.dll:0x870100 (called by the schema class ops 0x43f4d0)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess name; inlined into the class ops 0x43f4d0 (op 0)

    void UpdateOnRemove() override;                          // slot 10: server.dll:0x871db0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x870550
    void PickupBy(CBaseEntity* pOther) override;             // slot 268: server.dll:0x871840
    void StartAmbientSound();                      // server.dll:0x871350; guess: name
    void ItemTimeoutThink();                       // server.dll:0x871b10, set as think function at 0x870b27; guess: name
    bool CanBePickedUpBy(CBaseEntity* pOther);     // server.dll:0x871520; guess: name
    bool AllowPickupBy(CBaseEntity* pOther);       // server.dll:0x871640 (asks m_pAllowPickupScriptFunction); guess: name
    void OnTriggerHelperStartTouch(CBaseEntity* pOther); // server.dll:0x870e20 (598 B); guess: name
    void OnTriggerHelperTouch(CBaseEntity* pOther); // server.dll:0x871110; guess: name
    void OnTriggerHelperEndTouch(CBaseEntity* pOther);              // inlined into CItemGenericTriggerHelper::EndTouch (0x872340); guess: name
    void FirePlayerPulled(CBaseEntity* pOther);                     // server.dll:0x873d20 (77 B)

    SndOpEventGuid_t m_hAmbientSound;     // +0x878 empty value {0, -1}: server.dll:0x870250
    bool m_bHasTriggerRadius;             // +0x880
    bool m_bHasPickupRadius;              // +0x881
    uint8_t m_nRadiusFlagsRest[2];        // +0x882
    float m_flPickupRadiusSqr;            // +0x884
    float m_flTriggerRadiusSqr;           // +0x888
    float m_flLastPickupCheck;            // +0x88c
    bool m_bPlayerCounterListenerAdded;   // +0x890
    bool m_bPlayerInTriggerRadius;        // +0x891
    uint8_t m_nTriggerFlagsRest[6];       // +0x892
    uint64_t m_hSpawnParticleEffect;      // +0x898
    CUtlSymbolLarge m_pAmbientSoundEffect;          // +0x8a0
    bool m_bAutoStartAmbientSound;        // +0x8a8
    CUtlSymbolLarge m_pSpawnScriptFunction;         // +0x8b0
    uint64_t m_hPickupParticleEffect;     // +0x8b8
    CUtlSymbolLarge m_pPickupSoundEffect;           // +0x8c0
    CUtlSymbolLarge m_pPickupScriptFunction;        // +0x8c8
    uint64_t m_hTimeoutParticleEffect;    // +0x8d0
    CUtlSymbolLarge m_pTimeoutSoundEffect;          // +0x8d8
    CUtlSymbolLarge m_pTimeoutScriptFunction;       // +0x8e0
    CUtlSymbolLarge m_pPickupFilterName;            // +0x8e8
    CHandle<class CBaseFilter> m_hPickupFilter; // +0x8f0
    CEntityOutput m_OnPickup;             // +0x8f8
    CEntityOutput m_OnTimeout;            // +0x920
    CEntityOutput m_OnTriggerStartTouch;  // +0x948
    CEntityOutput m_OnTriggerTouch;       // +0x970
    CEntityOutput m_OnTriggerEndTouch;    // +0x998
    CUtlSymbolLarge m_pAllowPickupScriptFunction;   // +0x9c0
    float m_flPickupRadius;               // +0x9c8
    float m_flTriggerRadius;              // +0x9cc
    CUtlSymbolLarge m_pTriggerSoundEffect;          // +0x9d0
    bool m_bGlowWhenInTrigger;            // +0x9d8
    uint8_t m_glowColor[4];               // +0x9d9 (Color)
    bool m_bUseable;                      // +0x9dd
    uint8_t m_nUseableAlign[2];           // +0x9de
    CHandle<CItemGenericTriggerHelper> m_hTriggerHelper; // +0x9e0 (schema type registered by 0x43f4d0 op 0: CHandle of "CItemGenericTriggerHelper")
};
static_assert(offsetof(CItemGeneric, m_OnPickup) == 0x8f8, "CItemGeneric::m_OnPickup");
static_assert(offsetof(CItemGeneric, m_glowColor) == 0x9d9, "CItemGeneric::m_glowColor");
static_assert(offsetof(CItemGeneric, m_bUseable) == 0x9dd, "CItemGeneric::m_bUseable");
static_assert(sizeof(CItemGeneric) == 0x9e8, "CItemGeneric size");

// ---- CItemGenericTriggerHelper (schema server.dll.json: sizeof 0x640, 1 field, base CBaseModelEntity 0x638; RTTI vtable 0xf43a50) ----
class CItemGenericTriggerHelper : public CBaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess name; inlined into the class ops 0x43f360 (op 0)

    void StartTouch(CBaseEntity* pOther) override; // slot 117: server.dll:0x8722a0 (154 B)
    void EndTouch(CBaseEntity* pOther) override; // slot 119: server.dll:0x872340 (313 B)
    void InitTrigger(CItemGeneric* pParentItem, float flRadius); // server.dll:0x8720b0; guess: name
    void ItemGenericTriggerHelperTouch(CBaseEntity* pOther); // src: server.dll:0x872480, name from the function table of the datamap

    CHandle<CItemGeneric> m_hParentItem; // +0x638 (constructed as -1 inline in 0x43f360)
};
static_assert(offsetof(CItemGenericTriggerHelper, m_hParentItem) == 0x638, "CItemGenericTriggerHelper::m_hParentItem");
static_assert(sizeof(CItemGenericTriggerHelper) == 0x640, "CItemGenericTriggerHelper size");
