#pragma once
// src: RTTI (.?AVCDAC_Talent@@, .?AVCCheapFriendsAndFamilyDiscountTalent2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Talent 0x68 [4 fields]);
//      str ("Failed to load an Underlord talent - could not find item id %d.");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Talent & CCheapFriendsAndFamilyDiscountTalent2 header.

#include <stddef.h>
#include <stdint.h>

#include "dac_player_slot.h"
#include "server_dac_modifier_jull_happyhour.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// src: str "EUnitKeyword_%s" (server.dll:0x230640 builds the enumerator name from a keyword string and returns its value).
// Forward declaration only: the generated enum lives in the protobuf headers (do not include those in the same TU).
enum EUnitKeyword : int;
EUnitKeyword FUN_230640(const char* pszKeyword);

namespace DACTalentDetail {

struct CTalentDefInfo {
    uint64_t m_nHeader00;    // +0x00
    uint64_t m_nHeader08;    // +0x08
    uint64_t m_nHeader10;    // +0x10
    uint32_t m_nTalentID;    // +0x18
    uint32_t m_nFlags1c;     // +0x1c
    uint64_t m_nMeta20;      // +0x20
    uint64_t m_nMeta28;      // +0x28
    uint64_t m_nMeta30;      // +0x30
    uint64_t m_nMeta38;      // +0x38
    uint64_t m_nMeta40;      // +0x40
    uint64_t m_nMeta48;      // +0x48
    uint64_t m_nMeta50;      // +0x50
    uint64_t m_nMeta58;      // +0x58
    uint64_t m_nMeta60;      // +0x60
    uint64_t m_nMeta68;      // +0x68
    uint64_t m_nMeta70;      // +0x70
    uint64_t m_nMeta78;      // +0x78
    uint64_t m_nMeta80;      // +0x80
    uint64_t m_nMeta88;      // +0x88
    uint64_t m_nMeta90;      // +0x90
    uint64_t m_nMeta98;      // +0x98
    uint64_t m_nMetaA0;      // +0xa0
    uint64_t m_nMetaA8;      // +0xa8
    uint64_t m_nMetaB0;      // +0xb0
    uint64_t m_nMetaB8;      // +0xb8
    uint64_t m_nMetaC0;      // +0xc0
    uint64_t m_nMetaC8;      // +0xc8
    uint64_t m_nMetaD0;      // +0xd0
    uint64_t m_nMetaD8;      // +0xd8
    uint64_t m_nMetaE0;      // +0xe0
    uint64_t m_nMetaE8;      // +0xe8
    uint64_t m_nMetaF0;      // +0xf0
    uint64_t m_nMetaF8;      // +0xf8
    uint64_t m_nMeta100;     // +0x100
    uint64_t m_nMeta108;     // +0x108
    uint64_t m_nMeta110;     // +0x110
    uint64_t m_nMeta118;     // +0x118
    uint64_t m_nMeta120;     // +0x120
    uint64_t m_nMeta128;     // +0x128
    uint64_t m_nMeta130;     // +0x130
    uint64_t m_nMeta138;     // +0x138
    uint64_t m_nMeta140;     // +0x140
    uint64_t m_nMeta148;     // +0x148
    uint64_t m_nMeta150;     // +0x150
    uint64_t m_nMeta158;     // +0x158
    uint64_t m_nMeta160;     // +0x160
    uint64_t m_nMeta168;     // +0x168
    uint64_t m_nMeta170;     // +0x170
    uint64_t m_nMeta178;     // +0x178
    uint64_t m_nMeta180;     // +0x180
    uint64_t m_nMeta188;     // +0x188
    uint64_t m_nMeta190;     // +0x190
    uint64_t m_nMeta198;     // +0x198
    uint64_t m_nMeta1A0;     // +0x1a0
    uint64_t m_nMeta1A8;     // +0x1a8
    uint64_t m_nMeta1B0;     // +0x1b0
    uint64_t m_nMeta1B8;     // +0x1b8
    uint64_t m_nMeta1C0;     // +0x1c0
    uint64_t m_nMeta1C8;     // +0x1c8
    uint32_t m_nMeta1D0;     // +0x1d0
    bool m_bIsTalentValid;   // +0x1d4
    uint64_t m_nMeta1D8;     // +0x1d8
    uint64_t m_nMeta1E0;     // +0x1e0
    uint64_t m_nMeta1E8;     // +0x1e8
    uint64_t m_nMeta1F0;     // +0x1f0
    // guess: name. src: server.dll:0x2bfec0 compares the string, ignoring case, with the name its caller passes ("jull_talent_02",
    // "enno_talent_03" and 40 more call sites).
    CUtlString m_strTalentName; // +0x1f8
    uint64_t m_nMeta200;     // +0x200
    uint64_t m_nMeta208;     // +0x208
    KeyValues* m_pTalentKV;  // +0x210
};
static_assert(offsetof(CTalentDefInfo, m_nTalentID) == 0x18, "CTalentDefInfo::m_nTalentID");
static_assert(offsetof(CTalentDefInfo, m_strTalentName) == 0x1f8, "CTalentDefInfo::m_strTalentName");
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");
static_assert(offsetof(CTalentDefInfo, m_pTalentKV) == 0x210, "CTalentDefInfo::m_pTalentKV");

void KVCopySubkeys(KeyValues* pDest, KeyValues* pSrc, int32_t nFlags); // src: server.dll:0xbe3ab0
void KVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal);       // src: server.dll:0xbe8010

} // namespace DACTalentDetail

namespace DACTalentCoreDetail {

struct CTalentItemDefMap {
    DACTalentDetail::CTalentDefInfo* FindItemDef(uint32_t uItemDef, bool bCreate); // src: server.dll:0x9bc5c0
};

struct CTalentItemSchema {
    virtual ~CTalentItemSchema();
    CTalentItemDefMap m_Defs; // +0x08
};
static_assert(offsetof(CTalentItemSchema, m_Defs) == 0x08, "CTalentItemSchema::m_Defs");

CTalentItemSchema* GetItemSchema(); // src: server.dll:0x9c05d0
void FormatTalentError(void* pErrOut, const char* pszFmt, ...); // src: server.dll:0xb63b30

} // namespace DACTalentCoreDetail

// src: guess - auto-apply modifier settings subobject at CDAC_Talent +0x08..+0x48 (KeyValues keys in LoadKV 0x34cd70;
//      subobject construction matches both CTalentFactory<CDAC_Talent>::Create 0x3674a0 and derived factories 0x3658a0).
struct TalentAutoApply_t {
    int32_t m_nAutoApplyTeam = 3;                   // +0x00 1 "affects_friendly_team", 2 "affects_enemy_team"; default 3
    bool m_bAffectsRandomUnit = false;              // +0x04 "affects_random_unit"
    bool m_bAutoApplyModifier = false;              // +0x05 set once "auto_apply_modifier" names a modifier
    bool m_bApplyAfterKeywords = true;              // +0x06 "apply_after_keywords" (default 1)
    bool m_bAffectsUnderlord = false;               // +0x07 "affects_underlord"
    CUtlString m_strAutoApplyModifierName;          // +0x08 "modifier_name"
    CUtlVector<EUnitKeyword> m_vecAffectedKeywords; // +0x10 "affects_units_with_keyword" (comma-separated)
    CUtlVector<int32_t> m_vecAffectedEntIndices;    // +0x28 guess: 0x34caa0 applies only to units whose entity index is in it
};
static_assert(offsetof(TalentAutoApply_t, m_strAutoApplyModifierName) == 0x08, "TalentAutoApply_t::m_strAutoApplyModifierName");
static_assert(offsetof(TalentAutoApply_t, m_vecAffectedEntIndices) == 0x28, "TalentAutoApply_t::m_vecAffectedEntIndices");
static_assert(sizeof(TalentAutoApply_t) == 0x40, "TalentAutoApply_t size");

class CKV3TransferSaveContext;
class CKV3TransferLoadContext;
class CSchemaClassBinding;

// ---- CDAC_Talent (schema server.dll.json: sizeof 0x68, 4 fields) ----
class CDAC_Talent {
public:
    // src: guess - default settings from server.dll:0x3674a0 / 0x3658a0. The team is set on round start.
    CDAC_Talent()
        : m_uItemDef(0), m_pTalentKV(nullptr), m_pDef(nullptr) {
        m_bForceActive = false;
    }

    virtual CSchemaClassBinding* Schema_DynamicBinding();             // slot 0: server.dll:0x2de990 returns the binding 0x113c7f0
    virtual void SaveToKV3(CKV3TransferSaveContext* pContext);   // slot 1 (+0x08): server.dll:0xbf7b0, a jump to 0xbf7c0. guess: name
    virtual void LoadFromKV3(CKV3TransferLoadContext* pContext); // slot 2 (+0x10): server.dll:0xbfa00, a jump to 0xbfa10. guess: name
    // slot 3 (+0x18): server.dll:0x34ca20 (leaf, no unwind record; mac552 server 0x5f7710: byte slot, definition
    // pointer, tail call of LoadKV); seven overrides, each starting with this body. guess: name (the recorded
    // CCheapFriendsAndFamilyDiscountTalent2::Init is one of the overrides) and parameter names.
    virtual void Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef);
    virtual void OnRoundStart(int32_t nTeam); // src: guess - slot 4, 0x34ca50 and 0x351690 store the team
    virtual void Tt05(); virtual void Tt06(); virtual void Tt07();
    // slot 8 (+0x40): guess: name and parameter name. Empty in the base (server.dll:0x95180), six overrides; called
    // with one bool. CBloodPriceTalent's override (server.dll:0x34ea10) clears the player's reroll cost and, when the
    // bool is set, charges the talent's health price instead.
    virtual void OnShopReroll(bool bPaidReroll);
    // src: guess - slot 9 returns 0 in CDAC_Talent (0x95270) and 1 in CDeepCutsTalent (0xa1640).
    virtual int32_t Tt09(); virtual void Tt10();
    // src: guess - slot 11, server.dll:0x32c6d9 passes an int in edx and sums the results in edi.
    virtual int32_t Tt11(int32_t);
    virtual int32_t Tt12(int32_t); // slot 12: 0x34d8b0 tests edx, 0x95270 and 0xa1640 return 0 and 1
    // slot 13 (+0x68): guess: name and parameter name. Called for every talent of the player with the gold that earns
    // interest; the results are added to the interest (CDACPlayerState::PreCalculateEndOfRoundRewards, server.dll:0x32eecc).
    virtual int32_t GetBonusInterestGold(int nGold);
    virtual void Tt14();
    // slot 15 (+0x78): guess: name. Empty in the base, two overrides (CSoothingBalmTalent server.dll:0x34da30,
    // CWellTrainedTalent 0x351500): both heal the player whose combat result is a home win.
    virtual void OnCombatResult();
    virtual void LoadKV(); // slot 16 (+0x80): server.dll:0x34cd70 reads the optional auto-apply modifier settings from m_pTalentKV

    void LoadTalentFromItemDef(void* pErrOut);  // server.dll:0x34c9a0 (117 B)
    // guess: name. Chooses the unit that the modifier of the talent goes to.
    void ChooseRandomAffectedUnit(int32_t nTeam); // server.dll:0x34d050 (485 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbf7c0 (563 B), the body of slot 1. guess: name

    TalentAutoApply_t m_AutoApply;          // +0x08..+0x48 auto-apply modifier settings
    PlayerSlot_t m_nPlayerSlot;             // +0x48 schema type "PlayerSlot_t" (class ops server.dll:0x0bf3b1)
    int32_t m_nTeam;                        // +0x4c
    bool m_bForceActive;                    // +0x50
    uint32_t m_uItemDef;                    // +0x54
    KeyValues* m_pTalentKV;                 // +0x58
    DACTalentDetail::CTalentDefInfo* m_pDef;// +0x60
};
static_assert(offsetof(CDAC_Talent, m_AutoApply) == 0x08, "CDAC_Talent::m_AutoApply");
static_assert(offsetof(CDAC_Talent, m_nPlayerSlot) == 0x48, "CDAC_Talent::m_nPlayerSlot");
static_assert(offsetof(CDAC_Talent, m_nTeam) == 0x4c, "CDAC_Talent::m_nTeam");
static_assert(offsetof(CDAC_Talent, m_bForceActive) == 0x50, "CDAC_Talent::m_bForceActive");
static_assert(offsetof(CDAC_Talent, m_uItemDef) == 0x54, "CDAC_Talent::m_uItemDef");
static_assert(offsetof(CDAC_Talent, m_pTalentKV) == 0x58, "CDAC_Talent::m_pTalentKV");
static_assert(offsetof(CDAC_Talent, m_pDef) == 0x60, "CDAC_Talent::m_pDef");
static_assert(sizeof(CDAC_Talent) == 0x68, "CDAC_Talent size");

// guess: name; most likely a CDAC_NPC member in the shipped source. The talent of the unit's player in the current combat, by the
// name of its definition; null without one.
CDAC_Talent* DAC_FindUnitTalent(CDAC_NPC* pUnit, const char* pszTalentName); // server.dll:0x2bfec0 (378 B)

inline void CDAC_Talent::Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef)
{
    m_nPlayerSlot = unPlayerSlot;
    m_pDef = pDef;
    m_uItemDef = pDef->m_nTalentID;
    m_pTalentKV = pDef->m_pTalentKV;
    LoadKV();
}

// ---- CCheapFriendsAndFamilyDiscountTalent2 (base CDAC_Talent 0x68) ----
class CCheapFriendsAndFamilyDiscountTalent2 : public CDAC_Talent {
public:
    void ApplyToPlayer();                                                    // src: server.dll:0x34d7d0
    void Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef);   // server.dll:0x34d780 (56 B)
};
static_assert(sizeof(CCheapFriendsAndFamilyDiscountTalent2) == 0x68, "CCheapFriendsAndFamilyDiscountTalent2 size");

// ---- Talents that change the owning player's health (RTTI .?AVCSoothingBalmTalent@@, .?AVCBloodPriceTalent@@,
//      .?AVCWellTrainedTalent@@; one int after the 0x68-byte base, read as the amount by the overrides). guess: the
//      member names. ----
class CSoothingBalmTalent : public CDAC_Talent {
public:
    void OnCombatResult() override; // slot 15: server.dll:0x34da30 (158 B)

    int32_t m_nHealAmount; // +0x68
};
static_assert(offsetof(CSoothingBalmTalent, m_nHealAmount) == 0x68, "CSoothingBalmTalent::m_nHealAmount");

class CBloodPriceTalent : public CDAC_Talent {
public:
    void OnShopReroll(bool bPaidReroll) override; // slot 8: server.dll:0x34ea10 (229 B)

    int32_t m_nHealthCost; // +0x68
};
static_assert(offsetof(CBloodPriceTalent, m_nHealthCost) == 0x68, "CBloodPriceTalent::m_nHealthCost");

class CWellTrainedTalent : public CDAC_Talent {
public:
    void OnCombatResult() override; // slot 15: server.dll:0x351500 (170 B)

    int32_t m_nHealAmount; // +0x68
};
static_assert(offsetof(CWellTrainedTalent, m_nHealAmount) == 0x68, "CWellTrainedTalent::m_nHealAmount");

// ---- Talents whose Init override changes the owning player's state at once (RTTI .?AVCRecruiterTalent@@,
//      .?AVCCheapFriendsAndFamilyDiscountTalent@@, .?AVCGiveItemTalent@@). guess: the member name. ----
class CRecruiterTalent : public CDAC_Talent {
public:
    void Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) override; // slot 3: server.dll:0x34d8c0 (128 B)
};

class CCheapFriendsAndFamilyDiscountTalent : public CDAC_Talent {
public:
    void Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) override; // slot 3: server.dll:0x34d680 (143 B)

    int32_t m_nDiscount; // +0x68 taken off the gold cost of the first shop unit
};
static_assert(offsetof(CCheapFriendsAndFamilyDiscountTalent, m_nDiscount) == 0x68, "CCheapFriendsAndFamilyDiscountTalent::m_nDiscount");

class CGiveItemTalent : public CDAC_Talent {
public:
    void Init(PlayerSlot_t unPlayerSlot, DACTalentDetail::CTalentDefInfo* pDef) override; // slot 3: server.dll:0x34dd70 (194 B)
};
