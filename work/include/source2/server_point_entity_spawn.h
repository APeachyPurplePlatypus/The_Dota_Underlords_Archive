#pragma once
// CPointEntity::Spawn (server.dll:0x3adf50, vtable slot 7) as the Spawn functions of its derived classes expand it: a point
// entity has no bounds, so the two bounds keys are refused with a warning and dropped.
// src: str "Warning! Can't specify mins/maxs for point entities! (%s)\n". The written-out text is that of 0x3adf50. guess: function name
#include "server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

void EntityKeyValues_RemoveKey(CEntityKeyValues* pKeyValues, uint32_t nKeyHash); // src: server.dll:0xb38390

const uint32_t BOUNDS_KEY_1 = 0xb20e433du; // src: server.dll:0x3adf50; guess: which of the two is mins is not known
const uint32_t BOUNDS_KEY_2 = 0x158de25fu;

inline void PointEntity_Spawn(CPointEntity* pEntity, const CEntityKeyValues* pKeyValues) {
    CEntityKeyValues* pEditableKeyValues = const_cast<CEntityKeyValues*>(pKeyValues);
    if (pEditableKeyValues->HasKey(BOUNDS_KEY_1)) {
        const char* pszClassname = pEntity->m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClassname ? pszClassname : "");
        EntityKeyValues_RemoveKey(pEditableKeyValues, BOUNDS_KEY_1);
    }
    if (pEditableKeyValues->HasKey(BOUNDS_KEY_2)) {
        const char* pszClassname = pEntity->m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClassname ? pszClassname : "");
        EntityKeyValues_RemoveKey(pEditableKeyValues, BOUNDS_KEY_2);
    }
    pEntity->CBaseEntity::Spawn(pKeyValues);
}
