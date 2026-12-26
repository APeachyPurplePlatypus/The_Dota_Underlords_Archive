// src: str "Class: %s (%d)\n", "Total %d entities (%d empty)\n"; public Source SDK game/server/entitylist.cpp
//      CSortedEntityList::ReportEntityList
#include "source2/server_sorted_entity_list.h"

// src: public Source SDK util_shared.h
inline bool FStrEq(const char* sz1, const char* sz2) { return sz1 == sz2 || strcmp(sz1, sz2) == 0; }

// server.dll:0x7925e0
void CSortedEntityList::ReportEntityList() {
    const char* pLastClass = "";
    int count = 0;
    for (int i = 0; i < m_sortedList.Count(); i++) {
        CBaseEntity* pEntity = m_sortedList[i];
        if (!pEntity)
            continue;
        const char* pClassname = EntityClassname(pEntity);
        if (!FStrEq(pClassname, pLastClass)) {
            if (count) {
                if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
                    LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Class: %s (%d)\n", pLastClass, count);
            }
            pLastClass = pClassname;
            count = 1;
        } else {
            count++;
        }
    }
    if (pLastClass[0] && count) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Class: %s (%d)\n", pLastClass, count);
    }
    if (m_sortedList.Count()) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Total %d entities (%d empty)\n", m_sortedList.Count(), m_emptyCount);
    }
}
