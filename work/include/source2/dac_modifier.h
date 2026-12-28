#pragma once
// src: RTTI .?AVCDAC_Modifier@@ (server.dll vtable 0xdba700, 93 slots, no base class, 691 derived vtables);
//      schema (work/schemas/server.dll.json CDAC_Modifier, sizeof 0x840 = 2112 B, binding 0x113eba0);
//      constructor inlined in every CModifierFactory<T>::CreateNewModifier (server.dll 0x1de570 and siblings);
//      destructor 0x2a2b70; slot bodies and names per work/notes/dac-vtable-and-type-map.md section 1.1 / 2.6 / 3.1.
// Source 2 Dota Underlords CDAC_Modifier base class: the real virtual table and the base member layout.
// Slot names marked `// guess:` are descriptive guesses (owner ruling 2026-11-28); each is listed in
// work/notes/guessed-names.md with its evidence. Unk_<slot> marks slots that no class overrides and no code calls
// (shared `return false` / `return true` / `ret` stubs), kept as numbered placeholders inside the full table.

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"

class KeyValues;
class CDAC_NPC;
class CDAC_Ability;
class IModifierFactory;
class CDAC_ModifierManager;
class Vector;

// Result and parameter types of the modifierfunction handlers (+0xc8 table) are owned by
// work/src/server.dll/include/dac_modifier_events.h; only their names are needed here.
struct CModifierFunctionResult;
class CModifierParams;

// src: schema enum DOTAModifierAttribute_t (work/schemas/server.dll.json); CDAC_Modifier::m_iAttributes / GetAttributes.
enum DOTAModifierAttribute_t {
    MODIFIER_ATTRIBUTE_NONE = 0,
    MODIFIER_ATTRIBUTE_PERMANENT = 1,
    MODIFIER_ATTRIBUTE_MULTIPLE = 2,
    MODIFIER_ATTRIBUTE_IGNORE_INVULNERABLE = 4,
    MODIFIER_ATTRIBUTE_AURA_PRIORITY = 8,
    MODIFIER_ATTRIBUTE_KEEP_ON_DEATH = 16,
    MODIFIER_ATTRIBUTE_PERSISTS_COMBAT_END = 32,
};

// guess: name and member names. The 16-byte state mask CDAC_Modifier slot 88 zeroes on the stack and passes to
// CheckState (slot 2). Overrides set bit (1 << modifierstate) in m_nEnabledStates and clear it in
// m_nDisabledStates (0xd0160: `or [rdx],0x20; and [rdx+8],~0x20` = MODIFIER_STATE_STUNNED), or the reverse to
// force a state off (0xecaf0 Slardar_Amplify_Damage). Schema enum modifierstate has 48 values, so one qword each.
struct CModifierStateFlags {
    uint64_t m_nEnabledStates;  // +0x00
    uint64_t m_nDisabledStates; // +0x08
};
static_assert(sizeof(CModifierStateFlags) == 0x10, "CModifierStateFlags size");

// guess: name and member names. Element of CDAC_Modifier::m_iParticles (12 B): appended by FUN_2a3a20
// (index, priority, then four flag bytes; the first is stored as false), released by the destructor through
// g_pDACParticleManager (0x722f50) with the +0x08 flag as its destroy-immediately argument.
struct CDACModifierParticle {
    int32_t m_nParticleIndex;   // +0x00
    int32_t m_nPriority;        // +0x04
    bool m_bDestroyImmediately; // +0x08
    bool m_bStatusEffect;       // +0x09
    bool m_bHeroEffect;         // +0x0a
    bool m_bOverheadEffect;     // +0x0b
};
static_assert(sizeof(CDACModifierParticle) == 0x0c, "CDACModifierParticle size");

// guess: name and member name. The 8 bytes at CDAC_Modifier +0x008: the constructor clears them before the members of the
// initializer list that follow, so they belong to a member with a constructor of its own.
struct CModifierLinkState {
    CModifierLinkState() : m_nValue(0) {}
    uint64_t m_nValue;
};
static_assert(sizeof(CModifierLinkState) == 0x08, "CModifierLinkState size");

class CDAC_Modifier {
public:
    CDAC_Modifier(); // inline, body in dac_modifier_constructor.h
    // ---- virtual table (vtable 0xdba700; slot: base body rva) ----
    virtual const void* Schema_DynamicBinding();          // 0: 0xc8590 tail-calls the schema binding resolver (binding 0x113eba0); public Source 2 SDK name
    virtual ~CDAC_Modifier();                             // 1: scalar deleting dtor 0x1f80f0 -> ~CDAC_Modifier 0x2a2b70
    virtual void CheckState(CModifierStateFlags* pStates); // 2: 0x95180 empty; 63 overrides OR modifierstate bits (Dota CDOTA_Buff name)
    virtual int GetPriority();                            // 3: 0xa1640 return 1 = MODIFIER_PRIORITY_NORMAL
    virtual int GetAttributes();                          // 4: 0x148de0 return m_iAttributes
    virtual bool ShouldReplicateToClient();               // 5: 0xc85a0 return !IsHidden(); guess: 29 hidden visual modifiers (Spawn_Anim, TinyGrow, Weaver_Shukuchi, GenericInvisibility) return true
    virtual bool IsSynergyModifier();                     // 6: 0x95290 false; guess: true only in the 48 Synergy_* modifiers and their _Buff/_Debuff children
    virtual bool IsHidden();                              // 7: 0x95290 false; 283 overrides return true (Dota name)
    virtual bool IsDebuff();                              // 8: 0x2a46c0 parent m_iTeamNum != m_iTeam (Dota name)
    virtual bool Unk_9();                                 // 9: 0x951f0 return true; never overridden or called
    virtual bool DestroyOnExpire();                       // 10: 0xc85c0 return !IsPermanent(); guess: Dota CDOTA_Buff name
    virtual bool Unk_11();                                // 11: 0x95290 return false; never overridden or called
    virtual bool IsStunDebuff();                          // 12: 0x95290 false; true in 32 stun modifiers (Dota name)
    virtual bool Unk_13();                                // 13: 0x95290 return false; never overridden or called
    virtual bool Unk_14();                                // 14: 0x95290 return false; never overridden or called
    virtual bool IsTransformation();                      // 15: 0x95290 false; guess: true only in DragonKnight_DragonForm and Terrorblade_Metamorph
    virtual bool Unk_16();                                // 16: 0x95290 return false; never overridden or called
    virtual bool IsSynergySource();                       // 17: 0x95290 false; guess: true only in the 42 Synergy_<alliance> modifiers (subset of slot 6)
    virtual bool Unk_18();                                // 18: 0x95290 return false; never overridden or called
    virtual bool HasMotionControl();                      // 19: 0x2a4860 owner manager has a MODIFY_MOTION (215) list; guess: name
    virtual bool IsOutOfGame();                           // 20: 0x95290 false; guess: true only in EmberSpirit_SleightOfFist_InProgress/_Caster
    virtual bool UpdateMotion(float flDeltaTime);         // 21: 0x951f0 true; guess: motion modifiers (Tiny_Toss, Mirana_Arrow_Hop) override with a float argument
    virtual void Unk_22();                                // 22: 0x95180 empty; never overridden or called
    virtual void OnMotionFinished();                      // 23: 0x2a4bc0 re-places the parent's scene node; guess: Tidehunter_Ravage / Tusk_WalrusPunch_AirTime call it first
    virtual CDAC_Modifier* CopyToUnit(CDAC_NPC* pTarget); // 24: 0x2a4890 KeyValues(m_class) + "duration", AddNewModifier on pTarget; guess: name
    virtual bool IsPermanent();                           // 25: 0xc85e0 (GetAttributes() & MODIFIER_ATTRIBUTE_PERMANENT) || IsAura()
    virtual bool Unk_26();                                // 26: 0x95290 return false; never overridden or called
    virtual void IncrementStackCount();                   // 27: 0x2a3930 (Dota name)
    virtual void DecrementStackCount();                   // 28: 0x2a3980 (Dota name)
    virtual int GetStackCount();                          // 29: 0xc8620 return m_iStackCount
    virtual void SetStackCount(int nCount);               // 30: 0x2a39d0
    virtual void OnStackCountChanged(int nOldCount);      // 31: 0x95180 empty; called by 27/28/30 with the old count
    virtual float GetDieTime();                           // 32: 0x2a31f0 return m_flDieTime
    virtual float GetDuration();                          // 33: 0x2a3250 return m_flDuration
    virtual float GetCurrentTime();                       // 34: 0x2a3200 returns gpGlobals->curtime (0x125e630 +0x10); guess: name
    virtual const char* GetTexture();                     // 35: 0x2099e0 return ""; overrides return ability icon names (Dota name)
    virtual float GetRemainingTime();                     // 36: 0x2a3260 m_flDieTime - curtime
    virtual float GetElapsedTime();                       // 37: 0x2a32c0 GetDuration() - GetRemainingTime()
    // 38..43: three (int)/() overload pairs. Declaration order is the mac552 / linux552 vtable order (Itanium slots
    // 39,40,41 = the three () forms, 42,43,44 = the three (int) forms; callers passing 0x27b6..0x27b9 call +0x150 /
    // +0x158 / +0x160 there and +0x130 / +0x140 / +0x150 here). MSVC puts an overload set at its first declaration in
    // reverse declaration order, which gives the slots noted on each line. Every one is `return false` (0x95290) in
    // all 692 vtables; the () forms gate the "offensive_*" / "defensive_*" / "support_*" KV values (w215), the (int)
    // forms are called with the ids of the four placeable items (10166 healing_ward_new, 10167 barricade_new, 10168
    // tombstone_new, 10169 target_dummy_new: items.vdacdefs) by the summon-unit modifiers.
    // guess: all six names; the word GEM is the game's (str "CDACPlayerState::EquipGemInItem", client str
    // "DraggingItemWithOffensiveGem" / "...DefensiveGem" / "...SupportGem").
    virtual bool HasOffensiveGem();                       // 39
    virtual bool HasDefensiveGem();                       // 41
    virtual bool HasSupportGem();                         // 43
    virtual bool HasOffensiveGem(int nItemID);            // 38
    virtual bool HasDefensiveGem(int nItemID);            // 40
    virtual bool HasSupportGem(int nItemID);              // 42
    virtual bool IsAura();                                // 44: 0xc8630 return m_bIsAura
    virtual bool IsGroundThinker();                       // 45: 0x95290 false; guess: true only in ground thinkers (Viper_NetherToxin, Alchemist_AcidSpray_Thinker, Enigma_MidnightPulse)
    virtual const char* GetModifierAura();                // 46: 0xc8640 m_szModifierAura or ""
    virtual int GetAuraSearchTeam();                      // 47: 0xc8660
    virtual int GetAuraSearchType();                      // 48: 0xc8670
    virtual int GetAuraSearchFlags();                     // 49: 0x95230
    virtual int GetAuraRadius();                          // 50: 0xc8680
    virtual Vector GetOrigin();                           // 51: 0x2a3ba0 parent origin (by hidden pointer)
    virtual bool GetAuraEntityReject(CDAC_NPC* pEntity);  // 52: 0x95290 false (Dota name)
    virtual void GetAuraModifierKeyValues(KeyValues* pKV); // 53: 0x95180 empty; guess: 32 aura classes SetInt their values ("range", "armor_reduction") for the child
    virtual bool GetAuraIsHeal();                         // 54: 0xc8690 return m_bAuraIsHeal
    virtual void OnAuraApplied(CDAC_NPC* pUnit);          // 55: 0x95180 empty; never overridden, called by server.dll:0x2a3c40; guess: name
    virtual void OnAuraThink();                           // 56: 0x95180 empty; guess: 11 aura owners override (Drow_Trueshot_Aura, Dazzle_3star, Barricade_Aura)
    virtual bool ShouldDestroyOnAuraRefresh();            // 57: 0x951f0 return true; never overridden; guess: a refreshed aura (server.dll:0x2a42d0) ends the modifier on its units if true, else refreshes it
    virtual bool Unk_58();                                // 58: 0x95290 return false; never overridden or called
    virtual int IsAuraActive();                           // 59: 0xa1640 return 1; guess: Radiance returns !FUN_2b1cd0(parent)
    virtual void SetSynergyLevel(int nLevel);             // 60: 0x2a4840
    virtual int GetSynergyLevel();                        // 61: 0xc86a0
    virtual void SetSynergyKeyword(int nKeyword);         // 62: 0x2a4850
    virtual int GetSynergyKeyword();                      // 63: 0xc86b0
    virtual bool RemoveOnDeath();                         // 64: 0xc86c0 !(GetAttributes() & MODIFIER_ATTRIBUTE_KEEP_ON_DEATH)
    virtual bool RemoveOnCombatEnd();                     // 65: 0xc86e0 !(GetAttributes() & MODIFIER_ATTRIBUTE_PERSISTS_COMBAT_END)
    virtual void OnExpired();                             // 66: 0x95180 empty; guess: the manager 0x2a7590 calls it once the die time is reached, before it ends the modifier
    virtual void OnIntervalThink();                       // 67: 0x95180 empty; 127 overrides (Dota name)
    virtual void OnCreated(KeyValues* pKV);               // 68: 0x95180 empty; 613 overrides (Dota name)
    virtual void OnRefresh(KeyValues* pKV);               // 69: 0x95180 empty; 227 overrides (Dota name)
    virtual void OnRemoved();                             // 70: 0x95180 empty; guess: Dota lifecycle name; EnthrallVictim 0x34f760 overrides
    virtual void OnDestroy();                             // 71: 0x95180 empty; 81 overrides (Dota name)
    virtual bool CanExpire();                             // 72: 0x951f0 return true; guess: false keeps the manager 0x2a7590 from testing the die time
    virtual void OnThink();                               // 73: 0x95180 empty; guess: CDAC_Modifier_Charges 0x29d390 restores expired charges here
    virtual void SetDuration(float flDuration, bool bInformClient); // 74: 0x2a3870
    virtual void DeclareFunctions();                      // 75: 0x95180 empty; 401 overrides fill m_ModifierFunctions (Dota name)
    virtual bool Unk_76();                                // 76: 0x95290 return false; never overridden or called
    virtual const char* GetEffectName();                  // 77: 0x95270 return nullptr (Dota name)
    virtual int GetEffectAttachType();                    // 78: 0xa1640 return 1 = PATTACH_ABSORIGIN_FOLLOW (Dota name)
    virtual bool ShouldUseOverheadOffset();               // 79: 0x95290 false; guess: overhead-effect modifiers (Slark_Pounce_Disable, Axe_BerserkersCall) return true
    virtual const char* GetStatusEffectName();            // 80: 0x95270 return nullptr (Dota name)
    virtual int StatusEffectPriority();                   // 81: 0xb2c80 return -1 (Dota name)
    virtual const char* GetHeroEffectName();              // 82: 0x95270 return nullptr (Dota name)
    virtual int HeroEffectPriority();                     // 83: 0xb2c80 return -1 (Dota name)
    virtual bool Unk_84();                                // 84: 0x95290 return false; never overridden or called
    virtual bool ConsumeCharge();                         // 85: 0x95290 false; guess: CDAC_Modifier_Charges 0x29d230 overrides; CDAC_Ability slot 267 calls it
    virtual float GetAuraDuration();                      // 86: 0xc8700 return 0.5f (Dota default)
    virtual bool ProvidesTruesightOnTeam(int nTeam);      // 87: 0x95290 return false; guess: name and parameter. Called per modifier with a team number by the truesight test server.dll:0x2bb4c6 (answer cached per team in CDAC_ModifierManager::m_nHasTruesightForTeam); no override in build 552
    virtual int GetModifierStatusType();                  // 88: 0x2a4a20 kind of disable the modifier causes, from CheckState and m_classToken; guess: name. Overrides: Stunned 0xd0180, Weaver_Shukuchi 0xecb10 (return 13)
    virtual CDAC_NPC* GetForceAttackTarget();             // 89: 0x95270 nullptr; guess: Axe_BerserkersCall / TargetDummyTaunt return the caster
    virtual CDAC_NPC* GetPreferredTarget();               // 90: 0x95270 nullptr; guess: targeting modifiers (Anessix_EnthrallTargeting, Pangolier_ShieldCrash_Targeting, Synergy_Dwarf)
    virtual CDAC_NPC* GetRedirectedTarget(CDAC_NPC* pTarget); // 91: 0x95270 nullptr; guess: Jull_RowArmor returns the caster's current enemy, Synergy_DemonHunter tests the unit argument
    virtual void InitFromKeyValues(KeyValues* pKV);       // 92: 0x2a3300 "creationtime", "stack_count", "duration", then DeclareFunctions; guess: name

    // ---- members (schema offsets; non-schema members from constructor 0x1de570 and the slot bodies) ----
    // Non-virtual members (lt2, 2026-11-28; declarations only).
    // src: server.dll:0x2a3a20 (371 B, 7 chunks; 105 call sites). Appends a CDACModifierParticle to m_iParticles
    //      unless the index is already listed. Name, argument order and defaults follow the public Dota
    //      CDOTA_Buff::AddParticle(index, bDestroyImmediately, bStatusEffect, iPriority, bHeroEffect,
    //      bOverheadEffect); 72 of the 105 sites pass (false, false, -1, false, false).
    void AddParticle(int32_t nIndex, bool bDestroyImmediately = false, bool bStatusEffect = false,
                     int32_t nPriority = -1, bool bHeroEffect = false, bool bOverheadEffect = false);
    // src: server.dll:0x2a4660 (a leaf without unwind data; 26 call sites): m_hParent as a unit or null (Dota name)
    CDAC_NPC* GetParent() const;
    // src: server.dll:0x2a34a0 (968 B, 3 chunks; one call site, 0x2a65b8). Creates the particles named by
    //      GetEffectName / GetStatusEffectName / GetHeroEffectName (slots 77..83) and registers them with AddParticle.
    void CreateModifierParticles();         // guess: name
    // src: server.dll:0x2989e0 (291 B): the cached factory of GetModifierAura(). guess: name
    IModifierFactory* GetAuraFactory();
    // src: server.dll:0x2a3c40 (1670 B): gives the aura modifier to the units in the radius. guess: name
    void UpdateAura();
    // src: server.dll:0x2a42d0; call sites 0x249acf / 0x249ae7 (CDAC_Modifier_BlightStone ON_ATTACK_LANDED:
    //      `mov rcx,<FindModifierByName result>; lea rdx,[kv]; mov r8,<caster or null>; mov r9,<ability>`).
    // guess: re-applies an existing modifier with new KeyValues; name after the str "modifier_refresh" in its body.
    void Refresh(KeyValues* pKV, CDAC_NPC* pCaster, CDAC_Ability* pAbility);

    CModifierLinkState m_nLinkState;        // +0x008 guess: name/type; 8 bytes zeroed by the constructor, no reader found
    IModifierFactory* m_pFactory;           // +0x010 guess: name; the creating factory, stored last by the constructor, compared by CModifierFactory<T>::IsModifier
    CDAC_ModifierManager* m_pManager;       // +0x018 guess: name; owning manager (slot 19 reads its per-function byte map +0x40 / lists +0x30)
    CUtlSymbolLarge m_class;                // +0x020 schema (type id 0x1a)
    CUtlStringToken m_classToken;           // +0x028 schema (type id 0x1e)
    CUtlSymbolLarge m_szModifierAura;       // +0x030 schema (type id 0x1a); slot 46 returns it with a "" fallback
    IModifierFactory* m_pAuraFactory;       // +0x038 guess: name; factory of the aura modifier, looked up once (server.dll:0x2989e0); 0x33333 until then
    int32_t m_iIndex;                       // +0x040
    float m_flCreationTime;                 // +0x044
    int32_t m_iCreationFrame;               // +0x048
    float m_flLastAppliedTime;              // +0x04c
    float m_flDuration;                     // +0x050
    float m_flDieTime;                      // +0x054
    CHandle<CBaseEntity> m_hCaster;         // +0x058 schema CHandle (type id 0x2d); guess: template argument (lookups re-test m_bIsDACNPC)
    CHandle<CBaseEntity> m_hAbility;        // +0x05c schema CHandle; guess: template argument (users dynamic_cast to CDAC_Ability)
    CHandle<CBaseEntity> m_hParent;         // +0x060 schema CHandle; guess: template argument
    CHandle<CBaseEntity> m_hAuraOwner;      // +0x064 schema CHandle; guess: template argument
    int32_t m_iStackCount;                  // +0x068
    int16_t m_iAuraSearchTeam;              // +0x06c
    int16_t m_iAuraSearchType;              // +0x06e
    int32_t m_iAuraSearchFlags;             // +0x070
    int32_t m_iAuraRadius;                  // +0x074
    int32_t m_iTeam;                        // +0x078
    int32_t m_iAttributes;                  // +0x07c
    int32_t m_iSynergyLevel;                // +0x080
    int32_t m_iSynergyKeyword;              // +0x084
    int16_t m_iPaddingToMakeSchemaHappy2;   // +0x088 schema (type id 0x04)
    // schema bitfields, in schema order, packed into byte +0x08a (slots 44 / 54 read bits 0 / 3; the constructor
    // clears bit 2; find-by-name loops 0x1537b0 / 0x2fe870 skip `test byte [mod+0x8a],4`)
    bool m_bIsAura : 1;                     // +0x08a bit 0
    bool m_bIsAuraActiveOnDeath : 1;        // +0x08a bit 1
    bool m_bMarkedForDeletion : 1;          // +0x08a bit 2
    bool m_bAuraIsHeal : 1;                 // +0x08a bit 3
    bool m_bProvidedByAura : 1;             // +0x08a bit 4
    bool m_bPurgedDestroy;                  // +0x08b
    float m_flPreviousTick;                 // +0x08c
    float m_flThinkInterval;                // +0x090
    float m_flThinkTimeAccumulator;         // +0x094
    CUtlVector<CDACModifierParticle> m_iParticles; // +0x098 schema; element layout from FUN_2a3a20 / the destructor
    CUtlVector<CDAC_NPC*> m_vecAuraUnits;   // +0x0b0 guess: name; units in the aura radius (server.dll:0x2a3dec)
    // modifierfunction handler table, one entry per schema enum modifierfunction value (MODIFIER_FUNCTION_LAST =
    // 239): filled by DeclareFunctions (slot 75), dispatched by FUN_2a5700 as [mod + 0xc8 + 8 * function]
    // (work/notes/server.dll-modifier-event-handlers-w196.md); the constructor memsets 0x778 bytes.
    CModifierFunctionResult (CDAC_Modifier::*m_ModifierFunctions[239])(const CModifierParams& params); // +0x0c8
};

static_assert(offsetof(CDAC_Modifier, m_pFactory) == 0x010, "CDAC_Modifier::m_pFactory offset");
static_assert(offsetof(CDAC_Modifier, m_class) == 0x020, "CDAC_Modifier::m_class offset");
static_assert(offsetof(CDAC_Modifier, m_classToken) == 0x028, "CDAC_Modifier::m_classToken offset");
static_assert(offsetof(CDAC_Modifier, m_szModifierAura) == 0x030, "CDAC_Modifier::m_szModifierAura offset");
static_assert(offsetof(CDAC_Modifier, m_iIndex) == 0x040, "CDAC_Modifier::m_iIndex offset");
static_assert(offsetof(CDAC_Modifier, m_hCaster) == 0x058, "CDAC_Modifier::m_hCaster offset");
static_assert(offsetof(CDAC_Modifier, m_hParent) == 0x060, "CDAC_Modifier::m_hParent offset");
static_assert(offsetof(CDAC_Modifier, m_iTeam) == 0x078, "CDAC_Modifier::m_iTeam offset");
static_assert(offsetof(CDAC_Modifier, m_iPaddingToMakeSchemaHappy2) == 0x088, "CDAC_Modifier::m_iPaddingToMakeSchemaHappy2 offset");
static_assert(offsetof(CDAC_Modifier, m_bPurgedDestroy) == 0x08b, "CDAC_Modifier::m_bPurgedDestroy offset");
static_assert(offsetof(CDAC_Modifier, m_flThinkTimeAccumulator) == 0x094, "CDAC_Modifier::m_flThinkTimeAccumulator offset");
static_assert(offsetof(CDAC_Modifier, m_iParticles) == 0x098, "CDAC_Modifier::m_iParticles offset");
static_assert(offsetof(CDAC_Modifier, m_vecAuraUnits) == 0x0b0, "CDAC_Modifier::m_vecAuraUnits offset");
static_assert(offsetof(CDAC_Modifier, m_ModifierFunctions) == 0x0c8, "CDAC_Modifier::m_ModifierFunctions offset");
static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size mismatch");
