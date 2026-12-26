// src: disasm server.dll / client.dll choreography event & channel operations (4 pairs = 8 rows)
#include "source2/choreo_ops_ext_g16.h"

int32_t ChoreoTagTypeNameToEnum(const char* pszName) {
    for (int i = 0; i < 3; ++i) {
        const ChoreoTagTypeEntry_t* pEntry = &g_ChoreoTagTypeTable[i];
        if (V_stricmp_fast(pszName, pEntry->m_pszName) == 0) {
            return pEntry->m_nType;
        }
    }
    return 0;
}

void CChoreoEventRampExt::SetAbsoluteTime(float flTime) {
    if (!m_pOwner) {
        return;
    }
    float flStart = m_pOwner->m_flStartTime;
    float flDur = m_pOwner->GetDuration();
    m_flRelativeTime = (flTime - flStart) / flDur;
}

ChoreoEventTag_t* CChoreoEventControllerExt::FindTag(const char* pszName) {
    for (int i = 0; i < m_Tags.m_Size; ++i) {
        ChoreoEventTag_t* pTag = static_cast<ChoreoEventTag_t*>(m_Tags.m_Memory.m_pMemory) + i;
        if (pTag) {
            const char* pszTagName = pTag->m_Name.m_pString ? pTag->m_Name.m_pString : "";
            if (V_stricmp_fast(pszTagName, pszName) == 0) {
                return pTag;
            }
        }
    }
    return nullptr;
}

void* CChoreoChannelEvents::FindEventByID(int32_t nEventID) const {
    for (int i = 0; i < m_Events.m_Size; ++i) {
        void** ppElems = static_cast<void**>(m_Events.m_Memory.m_pMemory);
        void* pEvent = ppElems[i];
        if (ChoreoEvent_GetUniqueID(pEvent) == nEventID) {
            return pEvent;
        }
    }
    return nullptr;
}
