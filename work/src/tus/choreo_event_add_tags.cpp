// src: public Source SDK 2013 game/shared/choreoevent.cpp CChoreoEvent::AddAbsoluteTag and the event tags
//      (server.dll:0xb02ed0, 0xb036d0; client.dll:0xa37d90)

#include "source2/choreo_event_ops_g15.h"

CEventRelativeTag::CEventRelativeTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage) {
    m_Name = pszTagName;
    m_flPercentage = flPercentage;
    m_pOwner = pOwner;
}

CEventRelativeTag::CEventRelativeTag(const CEventRelativeTag& src) {
    m_Name = src.m_Name;
    m_flPercentage = src.m_flPercentage;
    m_pOwner = src.m_pOwner;
}

CFlexTimingTag::CFlexTimingTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage, bool bLocked)
    : CEventRelativeTag(pOwner, pszTagName, flPercentage) {
    m_bLocked = bLocked;
}

CFlexTimingTag::CFlexTimingTag(const CFlexTimingTag& src) : CEventRelativeTag(src) {
    m_bLocked = false;
    m_bLocked = src.m_bLocked;
}

CEventAbsoluteTag::CEventAbsoluteTag(CChoreoEventController* pOwner, const char* pszTagName, float flPercentage)
    : m_flPercentage(0.0f), m_pOwner(nullptr) {
    m_Name = pszTagName;
    m_flPercentage = flPercentage;
    m_pOwner = pOwner;
    m_bLocked = false;
    m_bLinear = false;
    m_bEntry = false;
    m_bExit = false;
}

CEventAbsoluteTag::CEventAbsoluteTag(const CEventAbsoluteTag& src) : m_flPercentage(0.0f), m_pOwner(nullptr) {
    m_Name = src.m_Name;
    m_flPercentage = src.m_flPercentage;
    m_pOwner = src.m_pOwner;
    m_bLocked = src.m_bLocked;
    m_bLinear = src.m_bLinear;
    m_bEntry = src.m_bEntry;
    m_bExit = src.m_bExit;
}

void CChoreoEventController::AddAbsoluteTag(AbsoluteTagType_t nType, const char* pszTagName, float flPercentage) {
    CEventAbsoluteTag newTag(this, pszTagName, flPercentage);
    m_AbsoluteTags[nType].AddToTail(newTag);

    // Sort tags
    CEventAbsoluteTag temp(reinterpret_cast<CChoreoEventController*>(0x1), "", 0.0f);
    for (int i = 0; i < m_AbsoluteTags[nType].Count(); i++) {
        for (int j = i + 1; j < m_AbsoluteTags[nType].Count(); j++) {
            CEventAbsoluteTag* t1 = &m_AbsoluteTags[nType][i];
            CEventAbsoluteTag* t2 = &m_AbsoluteTags[nType][j];

            if (t1->GetPercentage() > t2->GetPercentage()) {
                temp = *t1;
                *t1 = *t2;
                *t2 = temp;
            }
        }
    }
}

// server.dll:0xb036d0, called by CChoreoEvent::AddTimingTag (server.dll:0xb03250, parked)
template int CUtlVector<CFlexTimingTag>::AddToTail(const CFlexTimingTag&);
