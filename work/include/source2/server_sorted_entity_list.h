#pragma once
// src: public Source SDK game/server/entitylist.cpp CEntityReportLess, CSortedEntityList. ReportEntityList is out of line for its
//      caller (server.dll:0x747b48), so here the class is shared by two files.
#include "source2/server_entities.h"
#include "source2/tier1/utlsortvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

inline const char* EntityClassname(const CBaseEntity* pEntity) { return pEntity->m_pEntity->GetClassname(); }

class CEntityReportLess {
public:
    bool Less(CBaseEntity* const& src1, CBaseEntity* const& src2, void* pCtx) {
        return V_stricmp_fast(EntityClassname(src1), EntityClassname(src2)) < 0;
    }
};

class CSortedEntityList {
public:
    CSortedEntityList() : m_sortedList(), m_emptyCount(0) {}

    void AddEntityToList(CBaseEntity* pEntity) {
        if (!pEntity)
            m_emptyCount++;
        else
            m_sortedList.Insert(pEntity);
    }
    void ReportEntityList();

private:
    CUtlSortVector<CBaseEntity*, CEntityReportLess> m_sortedList;
    int m_emptyCount;
};
