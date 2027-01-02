// src: RTTI .?AVCStatusTagProxy@@ slot 1; str "AnimGraph Status Tag: \"%s\" %s at %.2f\n"; ConVar animgraph_debug_tags.
// Shared code: the client has the same class (client.dll:0x5e48c0). The global variables come from the server header.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/status_tag_proxy.h"

static inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return a.m_nHashCode == b.m_nHashCode; }

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ
extern ConVar animgraph_debug_tags;                               // src: server.dll:0x127b3d0, client.dll:0x11530f0

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// src: public Source SDK tier1/utlhashtable.h CUtlHashtable::Find
inline int FindCallbacks(const StatusTagCallbackTable_t& table, const CUtlStringToken& nName) {
    return table.DoLookup(nName, table.m_hash(nName));
}

// server.dll:0x6f1490, client.dll:0x5e48c0 (600 B), slot 1
void CStatusTagProxy::OnAnimTag(IAnimTag* pTag, void* pArg) {
    if (!pTag)
        return;

    IStatusAnimTag* pStatusTag = static_cast<IStatusAnimTag*>(pTag->QueryTagInterface(IStatusAnimTag::MyTypeID()));
    if (!pStatusTag)
        return;

    const StatusTagEvent_t* pEvent = static_cast<const StatusTagEvent_t*>(pArg);
    if (animgraph_debug_tags.GetInt()) {
        const char* pszEvent = "Fired";
        if (*pEvent == STATUS_TAG_START)
            pszEvent = "Start";
        else if (*pEvent == STATUS_TAG_END)
            pszEvent = "End";

        float flTime = CurTime();
        DevMsg("AnimGraph Status Tag: \"%s\" %s at %.2f\n", GetStringForToken(pStatusTag->GetStatusName()), pszEvent, flTime);
    }

    int nIndex = FindCallbacks(m_Callbacks, pStatusTag->GetStatusName());
    if (!m_Callbacks.IsValidHandle(nIndex))
        return;

    const CUtlVector<StatusTagCallback_t>& vecCallbacks = m_Callbacks.Element(nIndex);
    for (int i = 0; i < vecCallbacks.Count(); ++i) {
        StatusTagEvent_t nEvent = *pEvent;
        if (nEvent == STATUS_TAG_FIRED || (nEvent == STATUS_TAG_START && (vecCallbacks[i].m_nEvents & StatusTagCallback_t::ON_START)) ||
            (nEvent == STATUS_TAG_END && (vecCallbacks[i].m_nEvents & StatusTagCallback_t::ON_END)))
            vecCallbacks[i].m_Callback(nEvent);
    }
}
