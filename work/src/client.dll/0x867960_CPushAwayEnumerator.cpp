// src: RTTI (.?AVCPushAwayEnumerator@@ in client.dll:0x867960)
// Reconstructed CPushAwayEnumerator::EnumElement.

#include "../../include/source2/client_push_away_enumerator.h"

int32_t CPushAwayEnumerator::EnumElement(IPushAwayEntity* pEntity) {
    if (pEntity && pEntity->GetEntityInfo() && pEntity->GetEntityInfo()->m_nCategory == 0x14) {
        if (m_nCount < m_nMaxCount) {
            m_ppEnts[m_nCount] = pEntity;
            ++m_nCount;
        }
    }
    return 0;
}
