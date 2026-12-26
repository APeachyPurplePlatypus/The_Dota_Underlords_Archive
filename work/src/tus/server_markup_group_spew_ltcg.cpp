// src: str " - Markup group '%s' (%d members)\n", "Markup entities not in any group:\n"; console command "markup_group_spew"
//      (server.dll:0x75140); RTTI CMarkupManager; schema CMarkupVolumeTagged (m_bIsInGroup +0x674)
// Link-time build: the command handler jumps here without a value for `this`, and this function stores the unread register on
// entry. The object build does neither.
#include "source2/server_markup_volume_tagged.h"
#include "source2/markup_manager.h"

__declspec(dllimport) void Msg(const char* pszFormat, ...);

// The value type of the group table (RTTI). Members read by 0x88c7d0; guess: names
struct CMarkupManager::MarkupGroup_t {
    CUtlSymbolLarge m_sName;                    // +0x00
    CMarkupVolumeTagged* m_pGroupEntity;        // +0x08
    CUtlVector<CMarkupVolumeTagged*> m_Members; // +0x10
};

static inline const char* EntityName(const CBaseEntity* pEntity)
{
    return CUtlSymbolLarge(pEntity->m_pEntity->m_name).String();
}

extern CMarkupManager* g_pMarkupManager; // src: server.dll:0x12b6698

// server.dll:0x88c7d0 (510 B)
void CMarkupManager::SpewGroups()
{
    CMarkupManager* pManager = g_pMarkupManager;

    Msg("Markup groups:\n");
    for (CMarkupManager::GroupHandle_t i = pManager->FirstGroup(); i != (CMarkupManager::GroupHandle_t)-1; i = pManager->NextGroup(i)) {
        MarkupGroup_t* pGroup = pManager->m_Groups[i].m_pGroup;
        Msg(" - Markup group '%s' (%d members)\n", pGroup->m_sName.String(), pGroup->m_Members.Count());

        if (pGroup->m_pGroupEntity) {
            Msg("  o [%5d] '%s' (%s) [group entity]\n", pGroup->m_pGroupEntity->GetEntityIndex().Get(),
                EntityName(pGroup->m_pGroupEntity), pGroup->m_pGroupEntity->m_pEntity->GetClassname());
        } else {
            Msg("  o [no group entity]\n");
        }

        for (CMarkupVolumeTagged* pVolume : pGroup->m_Members)
            Msg("  + [%5d] '%s' (%s)\n", pVolume->GetEntityIndex().Get(), EntityName(pVolume), pVolume->m_pEntity->GetClassname());
    }

    Msg("Markup entities not in any group:\n");
    for (int i = 0; i < pManager->m_Volumes.Count(); i++) {
        CMarkupVolumeTagged* pVolume = pManager->m_Volumes[i];
        if (!pVolume->m_bIsInGroup)
            Msg("  + [%5d] '%s' (%s)\n", pVolume->GetEntityIndex().Get(), EntityName(pVolume), pVolume->m_pEntity->GetClassname());
    }
}

// server.dll:0x88d240 (15 B, a leaf without .pdata): the handler of the console command "markup_group_spew". guess: name
void CC_MarkupGroupSpew()
{
    if (g_pMarkupManager)
        g_pMarkupManager->SpewGroups();
}
