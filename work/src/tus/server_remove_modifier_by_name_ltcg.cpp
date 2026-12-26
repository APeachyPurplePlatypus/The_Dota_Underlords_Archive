// src: RTTI CDAC_Ability_Wisp_Relocate, CDAC_Ability_Meepo_Poof, CDAC_Modifier_Synergy_Dwarf; str "modifier_wisp_relocate_channel", "modifier_meepo_poof_channel", "modifier_dwarf_target"
// Callers of the function that ends a modifier (0x2a2d00), with its real body. Its source has four parameters and reads two; the shipped callers pass
// two (work/notes/server.dll-0x2a2d00-signature-ruling-nc1.md), so they were compiled with the body known, as in this link. 0x2a2d00 itself does not
// match: shipped 976 B; ours is larger because the Add of the combat log expands here, and 978 B with the message source in the link (search for the handler).
#include "source2/server_dac_underlord_thinker.h"
#include "source2/server_timers.h"
#include "source2/server_dac_gamerules_w20.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/dac_unit_runtime.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_unit_search.h"
#include "source2/tier1/keyvalues.h"

extern ConVar dac_ability_refcount_modifiers; // src: str, server.dll:0x126f810

struct ModifierSystem_t { // as in 0x2a5ae0_CDAC_ModifierManager_Dtor.cpp
    uint64_t m_u00[3];
    CUtlVector<CDAC_ModifierManager*> m_vecManagers; // +0x18
    int m_nHandlerCounts[MODIFIER_FUNCTION_LAST];    // +0x30 guess: name
};
extern ModifierSystem_t* g_pModifierSystem; // src: server.dll:0x125e608
static_assert(offsetof(ModifierSystem_t, m_nHandlerCounts) == 0x30, "m_nHandlerCounts");

void FUN_2b1d90(CDAC_NPC* pUnit, bool bUnknown); // server.dll:0x2b1d90

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

// server.dll:0x2a4660 (86 B leaf)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

// server.dll:0x2a2d00 (976 B, not matching). guess: name
void Server_DACModifierDestroy(CDAC_Modifier* pModifier, bool bPurged, CDAC_NPC* pSource, CDAC_Ability* pSourceAbility)
{
    if (pModifier->m_bMarkedForDeletion)
        return;
    pModifier->m_bMarkedForDeletion = true;

    if (g_pDACGameRules && pModifier->ShouldReplicateToClient() && g_pDACGameRules->m_pRoundCombat) {
        auto* event = g_pDACGameRules->m_pRoundCombat->add_events();
        event->set_event_time((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) - 10000.0f);
        event->set_target_entindex(LookupModifierParent(pModifier)->m_nEntIndex);
        event->mutable_details_modifier_destroy()->set_modifier_entindex(pModifier->m_iIndex);
    }

    if (auto* manager = pModifier->m_pManager) {
        for (int i = 0; i < MODIFIER_FUNCTION_LAST; ++i) {
            if (!manager->HasFunctionHandlers(i))
                continue;
            auto& handlers = manager->GetFunctionHandlers(i);
            int index;
            for (index = 0; index < handlers.Count(); ++index) {
                if (handlers[index].m_pModifier == pModifier)
                    break;
            }
            if (index == handlers.Count())
                continue;
            manager->GetFunctionHandlers(i).FastRemove(index);
            if (pModifier->m_ModifierFunctions[i])
                --g_pModifierSystem->m_nHandlerCounts[i];
        }
    }

    if (auto* parent = LookupModifierParent(pModifier)) {
        DACUnitRuntime* ai = parent->m_pUnitData;
        if (ai && ai->m_pMotionModifier == pModifier) {
            auto* controller = ai->m_pMotionModifier;
            ai->m_pMotionModifier = nullptr;
            if (controller)
                controller->OnMotionFinished();
        }
    }
    pModifier->OnRemoved();

    if (auto* ability = LookupModifierAbility(pModifier)) {
        if (ability->m_bRefCountsModifiers || dac_ability_refcount_modifiers.GetInt())
            --ability->m_iModifierRefCount;
    }
    if (auto* parent = LookupModifierParent(pModifier)) {
        FUN_2b1d90(parent, false);
        parent->RecalculateMaxHealth();
    }
    pModifier->m_bPurgedDestroy = bPurged;
    pModifier->OnDestroy();
}

// src: mac552 server 0x3573b0; DAC_Purge of server_dac_ability_cast.h with all four arguments of the last call: the caster of the source ability and
// the ability itself (mac552 0x357500, 0x35764d)
inline CDAC_NPC* GetModifierAbilityCaster(CDAC_Ability* pAbility)
{
    return ToDACNPC(EntityFromHandle(pAbility->m_hOwnerEntity));
}

inline int PurgeModifiers(CDAC_NPC* pUnit, CDAC_Ability* pSourceAbility, int nFlags)
{
    int nPurged = 0;
    for (int i = pUnit->m_pModifierManager->m_modifierlist.Count() - 1; i >= 0; --i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pUnit->m_pModifierManager, i, false);
        if (!pModifier)
            continue;
        if (pModifier->m_bMarkedForDeletion)
            continue;
        if (pModifier->IsPermanent())
            continue;
        if (nFlags & DAC_PURGE_STRONG) {
            if (!pModifier->DestroyOnExpire() && !pModifier->Unk_11())
                continue;
        } else if (!pModifier->DestroyOnExpire()) {
            continue;
        }
        if (!pModifier->IsDebuff() && !(nFlags & DAC_PURGE_BUFFS))
            continue;
        if (pModifier->IsDebuff() && !(nFlags & DAC_PURGE_DEBUFFS))
            continue;
        if ((nFlags & DAC_PURGE_THIS_FRAME_ONLY) && pModifier->m_iCreationFrame != gpGlobals->m_nFrameCount)
            continue;
        if (pModifier->IsStunDebuff() && !(nFlags & DAC_PURGE_STUNS))
            continue;
        Server_DACModifierDestroy(pModifier, true, GetModifierAbilityCaster(pSourceAbility), pSourceAbility);
        ++nPurged;
    }
    return nPurged;
}

class CDAC_Modifier_Puck_PhaseShift_Shifted : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x0f9c00 (361 B, slot 68), as in server_dac_modifiers_wave3.cpp. The first recorded caller of 0x2a2d00 in address order that passes
// true: without such a caller the flag is a constant and is not passed.
void CDAC_Modifier_Puck_PhaseShift_Shifted::OnCreated(KeyValues* pKV)
{
    (void)pKV;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    PurgeModifiers(GetModifierParent(this), pAbility, DAC_PURGE_DEBUFFS);
}

// src: public Source SDK FStrEq
inline bool FStrEq(const char* sz1, const char* sz2) { return sz1 == sz2 || strcmp(sz1, sz2) == 0; }

// Ends the first live modifier of that name. Expanded alike in 0x1537b0, 0x2fe870 and 0x33fb10. guess: name
inline void RemoveModifierByName(CDAC_ModifierManager* pManager, const char* pszName)
{
    for (int i = 0; i < pManager->m_modifierlist.Count(); ++i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pManager, i, false);
        if (pModifier && FStrEq(pModifier->m_class.String(), pszName)) {
            Server_DACModifierDestroy(pModifier, false, nullptr, nullptr);
            return;
        }
    }
}

class CDAC_Ability_Wisp_Relocate : public CDAC_Ability {
public:
    void OnChannelFinish(float flChannelTime) override;
};

// server.dll:0x1537b0 (296 B)
void CDAC_Ability_Wisp_Relocate::OnChannelFinish(float flChannelTime)
{
    RemoveModifierByName(GetOwnerUnit(this)->m_pModifierManager, "modifier_wisp_relocate_channel");
}

class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    void OnChannelFinish(float flChannelTime) override;

    CUtlVectorRaw m_vecUnk538; // +0x538 not read here
    CUtlVectorRaw m_vecUnk550; // +0x550 not read here
    int32_t m_nFXIndex;        // +0x568 guess: name
};
static_assert(offsetof(CDAC_Ability_Meepo_Poof, m_nFXIndex) == 0x568, "m_nFXIndex");

// server.dll:0x2fe870 (325 B)
void CDAC_Ability_Meepo_Poof::OnChannelFinish(float flChannelTime)
{
    g_pDACParticleManager->DestroyParticle(m_nFXIndex, true);
    RemoveModifierByName(GetOwnerUnit(this)->m_pModifierManager, "modifier_meepo_poof_channel");
}

class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier_Synergy {
public:
    void ClearTargetMarker(); // guess: name, as in 0x33f500
};

// server.dll:0x33fb10 (496 B)
void CDAC_Modifier_Synergy_Dwarf::ClearTargetMarker()
{
    CUtlVector<CDAC_NPC*> units;
    units = g_DACActiveNPCs;
    for (CDAC_NPC* pUnit : units) {
        if (GetParent()->InSameTeam(pUnit))
            continue;
        RemoveModifierByName(pUnit->m_pModifierManager, "modifier_dwarf_target");
    }
}
