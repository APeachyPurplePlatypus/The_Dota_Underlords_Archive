#pragma once
// src: RTTI (.?AVC_GameRules@@ in client.dll:0x861e10, 0x861ed0, 0x861f70)
//      schema (work/schemas/client.dll.json C_GameRules sizeof 8, 0 fields)
//      str "%s:  CGameRules::CGameRules destructed\n" @ 0xe8a0a8, "CL" @ 0xd6d9f4, "SOURCE2 SAVE COMMENT" @ 0xe8a050
// Canonical Source 2 C_GameRules header (reads tier1_containers.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier1_containers.h"
#include "client_entities.h" // Vector (CViewVectors)

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

class C_GameRules;
extern C_GameRules* g_pGameRules;  // src: client.dll:0x118eac0
extern int g_nLogChannelGameRules; // src: client.dll:0x115ac8c

class IGameRulesEntity {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147();
    virtual bool IsPlayer(); // slot 148 (+0x4a0)
};

struct CAmmoConVarData {
    uint8_t m_Opaque00[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before float value (+0x54)
    float m_flValue;          // +0x54
};
static_assert(offsetof(CAmmoConVarData, m_flValue) == 0x54, "m_flValue");

struct CAmmoConVarRef {
    uint8_t m_Opaque00[0x38];   // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque ConVar ref prefix before m_pParent (+0x38)
    CAmmoConVarData* m_pParent; // +0x38
};
static_assert(offsetof(CAmmoConVarRef, m_pParent) == 0x38, "m_pParent");

struct CAmmoDefEntry {
    uint8_t m_Opaque00[0x20];      // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque Ammo_t prefix before damage fields (+0x20)
    int32_t m_nPlrDmg;             // +0x20 (+0x30 in table)
    int32_t m_nNpcDmg;             // +0x24 (+0x34 in table)
    uint64_t m_nReserved28;        // +0x28
    CAmmoConVarRef* m_pPlrDmgCvar; // +0x30 (+0x40 in table)
    CAmmoConVarRef* m_pNpcDmgCvar; // +0x38 (+0x48 in table)
    uint64_t m_nReserved40;        // +0x40
};
static_assert(sizeof(CAmmoDefEntry) == 0x48, "CAmmoDefEntry size");

struct CAmmoDefTable {
    uint64_t m_nReserved00;      // +0x00
    int32_t m_nAmmoCount;        // +0x08 (+0x10b23f8)
    uint32_t m_nPad0C;           // +0x0c
    CAmmoDefEntry m_Entries[64]; // +0x10
};
static_assert(offsetof(CAmmoDefTable, m_nAmmoCount) == 0x08, "m_nAmmoCount");
static_assert(offsetof(CAmmoDefTable, m_Entries) == 0x10, "m_Entries");

struct CAmmoDefTable;
extern CAmmoDefTable g_AmmoDefTable; // src: client.dll:0x10b23f0
inline int32_t AmmoDef_PlrDamage(int32_t nAmmoType) {
    if (nAmmoType < 1 || nAmmoType >= g_AmmoDefTable.m_nAmmoCount) return 0;
    const CAmmoDefEntry& e = g_AmmoDefTable.m_Entries[nAmmoType];
    if (e.m_nPlrDmg != -1) return e.m_nPlrDmg;
    return e.m_pPlrDmgCvar ? static_cast<int32_t>(e.m_pPlrDmgCvar->m_pParent->m_flValue) : 0;
}
inline int32_t AmmoDef_NpcDamage(int32_t nAmmoType) {
    if (nAmmoType < 1 || nAmmoType >= g_AmmoDefTable.m_nAmmoCount) return 0;
    const CAmmoDefEntry& e = g_AmmoDefTable.m_Entries[nAmmoType];
    if (e.m_nNpcDmg != -1) return e.m_nNpcDmg;
    return e.m_pNpcDmgCvar ? static_cast<int32_t>(e.m_pNpcDmgCvar->m_pParent->m_flValue) : 0;
}

// ---- CViewVectors (Source SDK game/shared/gamerules.h; same layout as the server struct in server_entities.h) ----
struct CViewVectors {
    Vector m_vView;        // +0x00
    Vector m_vHullMin;     // +0x0c
    Vector m_vHullMax;     // +0x18
    Vector m_vDuckHullMin; // +0x24
    Vector m_vDuckHullMax; // +0x30
    Vector m_vDuckView;    // +0x3c
    Vector m_vObsHullMin;  // +0x48
    Vector m_vObsHullMax;  // +0x54
    Vector m_vDeadViewHeight; // +0x60 (public SDK; g_DefaultViewVectors holds 0 0 14)
};
static_assert(offsetof(CViewVectors, m_vDuckHullMin) == 0x24, "CViewVectors::m_vDuckHullMin");
static_assert(sizeof(CViewVectors) == 0x6c, "CViewVectors size");
extern const CViewVectors g_DefaultViewVectors; // src: client.dll:0x10b50c0 (used when g_pGameRules is NULL)

// RTTI vtable client.dll:0xe8bea8, 63 slots. Slots nobody in the recorded set calls keep a numbered placeholder with
// the body's address; 0xc306a4 is _purecall (abstract in C_GameRules), 0x74100 an empty body, 0x74430 `return true`,
// 0x74440 `return false`, 0x742a0 `return 0`.
class C_GameRules {
public:
    C_GameRules(); // expanded into the C_MultiplayRules factory 0x867400
    virtual void* Unk_00();   // slot 0: 0x8618f0
    virtual void Unk_01();
    virtual void GameInit(const struct EventGameInit_t& msg); // slot 2 (+0x10): CGameRulesGameSystem::GameInit (client.dll:0x861940) passes its own argument
    virtual void Unk_03();  virtual void Unk_04();  virtual void Unk_05();  // 1..21: 0x74100 (empty game-system hooks)
    virtual void Unk_06();  virtual void Unk_07();  virtual void Unk_08();  virtual void Unk_09();  virtual void Unk_10();
    virtual void Unk_11();  virtual void Unk_12();  virtual void Unk_13();  virtual void Unk_14();  virtual void Unk_15();
    virtual void Unk_16();  virtual void Unk_17();  virtual void Unk_18();  virtual void Unk_19();  virtual void Unk_20();
    virtual void Unk_21();
    virtual ~C_GameRules();   // slot 22: 0x861e10 (deleting destructor, str "%s:  CGameRules::CGameRules destructed\n")
    virtual bool Init();      // slot 23 (+0xb8): 0x74430 (called by CGameRulesGameSystem::GameInit client.dll:0x861ac2)
    virtual void Unk_24();    // slot 24: 0x74100
    // 25..34: pure here; Source SDK gamerules.h names and order (C_MultiplayRules bodies: 0x867500, 0x867520, 0x867540,
    // 0x867560, 0x867580 test the masks of slots 30..34)
    virtual bool Damage_IsTimeBased(int iDmgType) = 0;
    virtual bool Damage_ShouldGibCorpse(int iDmgType) = 0;
    virtual bool Damage_ShowOnHUD(int iDmgType) = 0;
    virtual bool Damage_NoPhysicsForce(int iDmgType) = 0;
    virtual bool Damage_ShouldNotBleed(int iDmgType) = 0;
    virtual int Damage_GetTimeBased() = 0;
    virtual int Damage_GetShouldGibCorpse() = 0;
    virtual int Damage_GetShowOnHud() = 0;
    virtual int Damage_GetNoPhysicsForce() = 0;
    virtual int Damage_GetShouldNotBleed() = 0;
    virtual bool Unk_35();    // slot 35: 0x74440
    virtual int Unk_36();     // slot 36: 0x742a0
    virtual void Unk_37();    // slot 37: 0x74100
    virtual float Unk_38();   // slot 38: 0x6673c0
    virtual const CViewVectors* GetViewVectors() const; // slot 39 (+0x138): 0x861e90; called by CGameMovement duck code (client.dll 0x85fd30, 0x85f940, 0x85ffa0, 0x860290) (Source SDK name)
    virtual float GetAmmoDamage(IGameRulesEntity* pAttacker, IGameRulesEntity* pVictim, int32_t nAmmoType); // slot 40 (+0x140): client.dll:0x861ed0
    virtual float Unk_41();   // slot 41: 0x6673d0 (`return 1.0f`)
    virtual bool Unk_42() = 0; // slot 42: pure (C_MultiplayRules: 0x74430, `return true`)
    virtual bool Unk_43();    // slot 43: 0x74440
    virtual void Unk_44();    // slot 44: 0x74100
    virtual void Unk_45();    // slot 45: 0x74100
    virtual bool Unk_46();    // slot 46: 0x74430
    virtual bool Unk_47();    // slot 47: 0x74430
    virtual int Unk_48();     // slot 48: 0x742a0
    virtual int Unk_49();     // slot 49: 0x742a0
    virtual int Unk_50();     // slot 50: 0x742a0
    virtual bool Unk_51();    // slot 51: 0x74430
    virtual bool Unk_52();    // slot 52: 0x74440
    virtual void Unk_53();    // slot 53: 0x6673e0
    virtual void Unk_54();    // slot 54: 0x8b910
    virtual bool Unk_55();    // slot 55: 0x74430
    virtual bool Unk_56();    // slot 56: 0x74430
    virtual C_BasePlayer* PlayerFromEntity(C_BaseEntity* pEntity); // slot 57 (+0x1c8): 0x861ea0 (dynamic_cast), called at 0x7c49a; guess: name
    // src: guess - slot 58 resolves targets after name and class searches fail (client.dll:0x73ebf8).
    virtual CEntityInstance* FindEntityByName(CEntityInstance* start, const char* name, CEntityInstance* searchingEntity,
                                              CEntityInstance* activator, CEntityInstance* caller);
    virtual int Unk_59();     // slot 59: 0x742a0
    virtual int Unk_60();     // slot 60: 0x742a0
    virtual CUtlString GetSaveComment(); // slot 61 (+0x1e8): client.dll:0x861f70
    virtual void Unk_62();    // slot 62: 0x74100
};
static_assert(sizeof(C_GameRules) == 8, "C_GameRules size");
