#pragma once
// src: RTTI + schema (work/schemas/server.dll.json: CDAC_Ability 0x538, CDAC_Item 0x578 with m_nTeamNumber @ +0x53c,
//            CDAC_Item_ArcaneBoots 0x638, CDAC_Item_Skadi 0x650, CDAC_Item_ShivasGuard 0x680);
//      disasm server.dll:0x224dd0, 0x28a180, 0x28ccf0 (52 B x3 scalar deleting dtors).
// Standalone Source 2 CDAC_Item & CDAC_Item_* scalar deleting destructor header
// (reads server_entities.h read-only; zero ODR clash with server_entities.h).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"

// Item ids are DACAbilityID_t too (dac_shareddefs.h): schema field `DACAbilityID_t m_unItemID` of
// DACItemChoiceReward_Choice and mac552 __PRETTY_FUNCTION__ "static CDAC_Item *CDAC_Item::CreateItem(int, DACAbilityID_t,
// const char *)"; no separate item-id type exists in any build (was the guessed wrapper CDAC_ItemID).
#include "dac_shareddefs.h"

class CDAC_Item : public CDAC_Ability {
public:
    void Precache(struct CItemPrecacheContext* pContext); // slot 5: server.dll:0x220b60
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2208a0
    KeyValues3* GetAbilityKeyValues() override; // slot 262 (+0x830): server.dll:0x220c60

    // own vtable slots 271..278 (RTTI vtable server.dll:0xc9c6d8, 279 slots; work/notes/dac-vtable-and-type-map.md 1.3)
    virtual bool IsLegacyItem();        // slot 271 (+0x878): guess: base false; only CDAC_Item_RadianceOld returns true
    virtual void OnItemEquipped();      // slot 272 (+0x880): guess: 0x220ca0 RefreshIntrinsicModifier() then 0xcc860(this)
    virtual void OnItemUnequipped();    // slot 273 (+0x888): guess: base empty, no override; one caller, pairs with slot 272
    virtual void Unk_274();             // slot 274 (+0x890): empty; no override, no caller
    virtual DACAbilityID_t GetItemID();    // slot 275 (+0x898): 0xb6810 returns the +0x538 id by value (key of IDACGameManager::FindItemDefinition)
    // 276..278 guess: names. The game's word is GEM (str "CDACPlayerState::EquipGemInItem", client str "DACSocketGem",
    // "DraggingItemWithOffensiveGem" / "...DefensiveGem" / "...SupportGem"; items.vdacdefs key prefixes offensive_ /
    // defensive_ / support_). Slot order from the keys read behind each call (Horn of the Alpha 0x2704a0: slot 276
    // gates offensive_bonus_attack_count, slot 277 defensive_bonus_max_hp).
    virtual bool HasOffensiveGem();     // slot 276 (+0x8a0): guess: base false, no override; items add their offensive_* bonus when true
    virtual bool HasDefensiveGem();     // slot 277 (+0x8a8): guess: as slot 276, defensive_* bonus
    virtual bool HasSupportGem();       // slot 278 (+0x8b0): guess: as slot 276, support_* bonus

    DACAbilityID_t m_ItemID;         // +0x538 returned by value by GetItemID (slot 275, server.dll:0xb6810)
    int32_t m_nTeamNumber;           // +0x53c (schema: CDAC_Item::m_nTeamNumber)
    CUtlVector<float> m_vecCooldown;    // +0x540 src: item key "cooldown" (Spawn of CDAC_Item_BlinkDagger server.dll:0x231a00)
    CUtlVector<int32_t> m_vecManaCost;  // +0x558 src: item key "manaCost" (Spawn of CDAC_Item_MekansmOld server.dll:0x23dbd0)
    uint64_t m_nItemMetadata;        // +0x570
};
static_assert(offsetof(CDAC_Item, m_nTeamNumber) == 0x53c, "CDAC_Item::m_nTeamNumber");
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item size");

// Members: the eight per-level lists Spawn server.dll:0x223d90 loads, named after their item keys (ab2 2026-11-29).
class CDAC_Item_ArcaneBoots : public CDAC_Item {
public:
    CDAC_Item_ArcaneBoots(); // server.dll:0x224cd0
    virtual ~CDAC_Item_ArcaneBoots() override;
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x223d90
    bool CheckCastCondition() override;                      // slot 236: server.dll:0x224260
    void OnSpellStart() override;                            // slot 245: server.dll:0x2243c0

    CUtlVector<int32_t> m_vecReplenishRadius;        // +0x578 src: item key "replenish_radius"
    CUtlVector<int32_t> m_vecReplenishAmount;        // +0x590 src: item key "replenish_amount"
    CUtlVector<int32_t> m_vecManaTriggerPercentage;  // +0x5a8 src: item key "mana_trigger_percentage"
    CUtlVector<int32_t> m_vecOffensiveSpellAmp;      // +0x5c0 src: item key "offensive_spell_amp"
    CUtlVector<int32_t> m_vecDefensiveArmor;         // +0x5d8 src: item key "defensive_armor"
    CUtlVector<int32_t> m_vecSupportReplenishAmount; // +0x5f0 src: item key "support_replenish_amount"
    CUtlVector<float> m_vecOffensiveDuration;        // +0x608 src: item key "offensive_duration"
    CUtlVector<float> m_vecDefensiveDuration;        // +0x620 src: item key "defensive_duration"
};
static_assert(offsetof(CDAC_Item_ArcaneBoots, m_vecDefensiveDuration) == 0x620, "CDAC_Item_ArcaneBoots::m_vecDefensiveDuration");
static_assert(sizeof(CDAC_Item_ArcaneBoots) == 0x638, "CDAC_Item_ArcaneBoots size");

class CDAC_Item_Skadi : public CDAC_Item {
public:
    CDAC_Item_Skadi(); // server.dll:0x28cbe0
    virtual ~CDAC_Item_Skadi() override;
    CUtlVectorRaw m_vecSpecial[9]; // +0x578..+0x650
};
static_assert(sizeof(CDAC_Item_Skadi) == 0x650, "CDAC_Item_Skadi size");

class CDAC_Item_ShivasGuard : public CDAC_Item {
public:
    CDAC_Item_ShivasGuard(); // server.dll:0x28a050
    virtual ~CDAC_Item_ShivasGuard() override;
    CUtlVectorRaw m_vecSpecial[11]; // +0x578..+0x680
};
static_assert(sizeof(CDAC_Item_ShivasGuard) == 0x680, "CDAC_Item_ShivasGuard size");

// src: RTTI and schema CDAC_Item_Pipe. Spawn (server.dll:0x281d90) loads the per-level lists by item key.
class CDAC_Item_Pipe : public CDAC_Item {
public:
    CDAC_Item_Pipe();
    void Spawn(const CEntityKeyValues* pKeyValues) override;
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecBarrierRadius;          // +0x578
    CUtlVector<int32_t> m_vecBarrierAmount;          // +0x590
    CUtlVector<float> m_vecBarrierDuration;          // +0x5a8
    CUtlVector<int32_t> m_vecManaTriggerPercentage;  // +0x5c0
    CUtlVector<int32_t> m_vecBonusMagicalResistance; // +0x5d8
    CUtlVector<int32_t> m_vecOffensiveAoeDamage;     // +0x5f0
    CUtlVector<int32_t> m_vecOffensiveAoeRadius;     // +0x608
    CUtlVector<int32_t> m_vecDefensiveBarrierAmount; // +0x620
    bool m_bManaTriggerHit = false;
};
static_assert(offsetof(CDAC_Item_Pipe, m_vecDefensiveBarrierAmount) == 0x620, "m_vecDefensiveBarrierAmount");
static_assert(offsetof(CDAC_Item_Pipe, m_bManaTriggerHit) == 0x638, "CDAC_Item_Pipe::m_bManaTriggerHit");
static_assert(sizeof(CDAC_Item_Pipe) == 0x640, "CDAC_Item_Pipe size");
