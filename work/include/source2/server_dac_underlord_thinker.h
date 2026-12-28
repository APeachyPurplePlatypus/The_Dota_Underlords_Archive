#pragma once
// src: RTTI (.?AVCDAC_Underlord_Thinker@@, .?AVCDAC_ModifierManager@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Underlord_Thinker 0x448 [0 fields],
//              CDAC_ModifierManager 0x140 [8 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Underlord_Thinker & CDAC_ModifierManager header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"
#include "dac_modifier.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class CDAC_Modifier;
class CDAC_Ability;
class KeyValues;
class CModifierParams;
struct CModifierFunctionResult;

// One registered modifierfunction handler: the modifier and its handler (pointer to member, 8 bytes).
// guess: type and member names. Layout from the inline property sums (server.dll:0x2908d0 `mov rcx,[rbx]; lea rdx,
// [result]; mov r8,params; call [rbx+8]; add rbx,0x10`) and the dispatcher server.dll:0x2a5700.
struct ModifierFunctionHandler_t {
    CDAC_Modifier* m_pModifier;                                                    // +0x00
    CModifierFunctionResult (CDAC_Modifier::*m_pfnHandler)(const CModifierParams&); // +0x08
};
static_assert(sizeof(ModifierFunctionHandler_t) == 0x10, "ModifierFunctionHandler_t size");

// The value of MODIFIER_FUNCTION_LAST in schema enum modifierfunction. The enum is declared in dac_modifier_events.h, which includes this header;
// 0x39dcc0_CDAC_Underlord_Thinker_Ctor.cpp compares the two. guess: name
static const int k_nModifierFunctionCount = 239;
static const uint8_t k_nNoFunctionHandlerList = 0xff; // guess: name

// ---- CDAC_ModifierManager (schema server.dll.json: sizeof 0x140, 8 fields) ----
class CDAC_ModifierManager {
public:
    virtual void OnModifierEvent(); // vptr at +0x00 (non-virtual dtor at server.dll:0x2a5ae0)
    CDAC_ModifierManager();         // expanded in the constructors of the owners, e.g. server.dll:0x39dcf0
    ~CDAC_ModifierManager();        // src: server.dll:0x2a5ae0
    // src: server.dll:0x2a5c40 (937 B); str "BaseClass", "stack_count", "existing_duration". guess: name (Dota AddNewModifier).
    // Called through the inline wrapper CDAC_NPC::AddNewModifier (server.dll:0x2b3190) with m_iLockRefCount raised.
    CDAC_Modifier* AddNewModifier(CBaseEntity* pCaster, CDAC_Ability* pAbility, const char* pszModifierName, KeyValues* pKV);
    // src: server.dll:0x298c50 (rcx = manager, rdx = modifier name, r8 = caster or null). guess: name (Dota
    // CDOTA_ModifierManager::FindModifierByNameAndCaster shape; the free-function stand-ins Server_DACFindModifierByName /
    // ModifierMgrFindByName of other headers name the same function).
    CDAC_Modifier* FindModifierByName(const char* pszModifierName, CBaseEntity* pCaster);

    // +0x08, four bytes of padding after it: the constructor stores 4 bytes and AddNewModifier (server.dll:0x2a5c69) looks them up as an entity handle.
    CEntityHandle m_hModifierParent;
    // src: server.dll:0x298f20 (rcx = manager, edx = modifierfunction): the handler list of one modifierfunction, created
    // when the function has none yet (byte map entry 0xff). guess: name.
    CUtlVector<ModifierFunctionHandler_t>& GetFunctionHandlers(int nFunction);
    // guess: inline test in front of every inline property sum (`movzx eax,byte [mgr+0x40+N]; cmp al,0xff; je; lea
    // rdx,[rax+rax*2]; mov rax,[mgr+0x30]; cmp dword [rax+rdx*8],0; jle`, server.dll:0x290886, 0xc8a51).
    bool HasFunctionHandlers(int nFunction) const
    {
        uint8_t iList = m_iFunctionHandlerList[nFunction];
        return iList != k_nNoFunctionHandlerList && m_vecFunctionHandlers[iList].Count() > 0;
    }

    // src: server.dll:0xc8a20 (268 B; callers 0x2b28b0 status-resisted duration, 0x2b239f, 0xce046, 0x2b8cb1): the
    // handlers' percentages combined multiplicatively, returned as 1 + (1 - product of (1 - value / 100)); a value
    // above 99.99 zeroes the product; 1.0 when the function has no handler. guess: name.
    float GetDiminishingPercentageFactor(int nFunction, const CModifierParams& params);

    // The part of the handlers' values that the casters of their modifiers add with
    // MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE_SOURCE; called for the health regeneration properties. guess: name.
    float GetSourceAmplifiedSum(int nFunction); // src: server.dll:0x2a6840 (763 B)
    // Appends the modifiers whose handler of one modifierfunction returns a value above 0. guess: name.
    void CollectModifiersWithPositiveValue(CUtlVector<CDAC_Modifier*>& vecModifiers, int nFunction, const CModifierParams& params); // src: server.dll:0x2a6e50 (359 B)

    CUtlVector<void*> m_modifierlist;       // +0x10..+0x28 (schema m_modifierlist spans +0x10..+0x130)
    // The rest of the schema span (work/notes/dac-vtable-and-type-map.md 1.2): one handler list per modifierfunction in
    // use and a byte index per modifierfunction (0xff = no list).
    CUtlVector<CUtlVector<ModifierFunctionHandler_t>> m_vecFunctionHandlers; // +0x28 guess: name (24-byte lists, size +0x28, elements +0x30)
    uint8_t m_iFunctionHandlerList[k_nModifierFunctionCount]; // +0x40..+0x12f guess: name; index = modifierfunction (the constructor fills 239 bytes)
    int16_t m_nHasTruesightForTeam;         // +0x130
    int16_t m_nHasTruesightForTeamValid;    // +0x132
    int16_t m_nProvidesFOWPositionForTeam;  // +0x134
    int16_t m_nProvidesFOWPositionForTeamValid; // +0x136
    int32_t m_iBuffIndex;                   // +0x138
    int32_t m_iLockRefCount;                // +0x13c
};
static_assert(offsetof(CDAC_ModifierManager, m_hModifierParent) == 0x08, "CDAC_ModifierManager::m_hModifierParent");
static_assert(offsetof(CDAC_ModifierManager, m_modifierlist) == 0x10, "CDAC_ModifierManager::m_modifierlist");
static_assert(offsetof(CDAC_ModifierManager, m_vecFunctionHandlers) == 0x28, "CDAC_ModifierManager::m_vecFunctionHandlers");
static_assert(offsetof(CDAC_ModifierManager, m_iFunctionHandlerList) == 0x40, "CDAC_ModifierManager::m_iFunctionHandlerList");
static_assert(offsetof(CDAC_ModifierManager, m_nHasTruesightForTeam) == 0x130, "CDAC_ModifierManager::m_nHasTruesightForTeam");
static_assert(offsetof(CDAC_ModifierManager, m_nHasTruesightForTeamValid) == 0x132, "CDAC_ModifierManager::m_nHasTruesightForTeamValid");
static_assert(offsetof(CDAC_ModifierManager, m_nProvidesFOWPositionForTeam) == 0x134, "CDAC_ModifierManager::m_nProvidesFOWPositionForTeam");
static_assert(offsetof(CDAC_ModifierManager, m_nProvidesFOWPositionForTeamValid) == 0x136, "CDAC_ModifierManager::m_nProvidesFOWPositionForTeamValid");
static_assert(offsetof(CDAC_ModifierManager, m_iBuffIndex) == 0x138, "CDAC_ModifierManager::m_iBuffIndex");
static_assert(offsetof(CDAC_ModifierManager, m_iLockRefCount) == 0x13c, "CDAC_ModifierManager::m_iLockRefCount");
static_assert(sizeof(CDAC_ModifierManager) == 0x140, "CDAC_ModifierManager size");

inline CDAC_ModifierManager::CDAC_ModifierManager()
{
    memset(m_iFunctionHandlerList, k_nNoFunctionHandlerList, sizeof(m_iFunctionHandlerList));
    m_nHasTruesightForTeam = 0;
    m_nHasTruesightForTeamValid = 0;
    m_nProvidesFOWPositionForTeam = 0;
    m_nProvidesFOWPositionForTeamValid = 0;
    m_iBuffIndex = 0;
    m_iLockRefCount = 0;
}

namespace DACUnderlordThinkerDetail {

class CBaseEntityDtorBase : public CBaseEntity {
public:
    virtual ~CBaseEntityDtorBase() override; // src: server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
};
static_assert(sizeof(CBaseEntityDtorBase) == 0x440, "CBaseEntityDtorBase size");

} // namespace DACUnderlordThinkerDetail

// ---- CDAC_Underlord_Thinker (schema server.dll.json: sizeof 0x448, 0 fields, base CBaseEntity 0x440) ----
class CDAC_Underlord_Thinker : public DACUnderlordThinkerDetail::CBaseEntityDtorBase {
public:
    CDAC_Underlord_Thinker();                    // server.dll:0x39dcc0 (246 B)
    virtual ~CDAC_Underlord_Thinker() override; // server.dll:0x39ddc0 (120 B, ??_GCDAC_Underlord_Thinker)
    static CDAC_Underlord_Thinker* CreateUnderlordThinker(int nTeam); // server.dll:0x39da30; str "CDAC_Underlord_Thinker::CreateUnderlordThinker"

    CDAC_ModifierManager* m_pModifierManager;   // +0x440
};
static_assert(offsetof(CDAC_Underlord_Thinker, m_pModifierManager) == 0x440, "CDAC_Underlord_Thinker::m_pModifierManager");
static_assert(sizeof(CDAC_Underlord_Thinker) == 0x448, "CDAC_Underlord_Thinker size");
