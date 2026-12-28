#pragma once
#include "markup_manager.h"

// src: guess - SpewGroups (server.dll:0x88c82f..0x88c8e6) reads the group entity and its member volumes.
struct CMarkupManager::MarkupGroup_t {
    CUtlString m_Name;
    CMarkupVolumeTagged* m_pGroupVolume;
    CUtlVector<CMarkupVolumeTagged*> m_Volumes;
};
static_assert(sizeof(CMarkupManager::MarkupGroup_t) == 0x28, "MarkupGroup_t size");

// src: guess - server.dll:0x890f80 clears both parts of the stable table, starting at its index.
void ClearMarkupGroupTable(CMarkupManager::GroupIndex_t* pIndex);
