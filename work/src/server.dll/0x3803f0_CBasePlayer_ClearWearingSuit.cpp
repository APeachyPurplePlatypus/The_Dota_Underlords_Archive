// src: FUN_3803f0 RTTI CBasePlayer; schema CPlayerLocalData::m_bWearingSuit
// Recipe: game, 14.29.30037 valve /d2OptimizeMagicStatics-
#include "../../include/source2/server_entities.h"

void CBasePlayer::FUN_3803f0() {
    if (m_Local.m_bWearingSuit != false) {
        m_Local.NetworkStateChanged(offsetof(CPlayerLocalData, m_bWearingSuit), -1, ChangeAccessorFieldPathIndex_t());
        m_Local.m_bWearingSuit = false;
    }
}
