// src: RTTI (.?AVCTraceFilterSkipPlayerAndViewModel@@ in client.dll:0x8482d0)
// Reconstructed CTraceFilterSkipPlayerAndViewModel::ShouldHitEntity.

#include "../../include/source2/client_trace_filter_skip_player.h"

bool CTraceFilterSkipPlayerAndViewModel::ShouldHitEntity(ITraceFilterEntity* pEntity) {
    if (!pEntity) {
        return true;
    }
    ITraceFilterModelEntity* pModel = pEntity->GetBaseModelEntity();
    if (pModel && pModel->IsViewModel()) {
        return false;
    }
    if (pEntity == m_pSkipA || pEntity == m_pSkipB) {
        return false;
    }
    if (m_bSkipAllPlayers && pEntity->IsPlayer()) {
        return false;
    }
    if (pEntity->GetCollisionInfo() && pEntity->GetCollisionInfo()->m_nCategory == 5) {
        return false;
    }
    if (pEntity->GetCollisionInfo() && pEntity->GetCollisionInfo()->m_nCategory == 6) {
        return false;
    }
    return true;
}
