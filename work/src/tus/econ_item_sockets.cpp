// src: RTTI (.?AVCItemSocket_Strange@@, .?AVCItemSocket_Effect@@, .?AVCItemSocket_Spectator@@;
//            .?AV?$TItemSocket@VCProtoItemSocket_Strange@@@@, ..._Effect, ..._Spectator);
//      str "#Attrib_Particle%u", "Econ_Socket_Spectator_Type", "%u", "%.1f", "Name";
//      server.dll:0x9bebf0 (268 B), 0x9beef0 (367 B), 0x9bf570 (788 B, 3 chunks),
//      0x9bf890 (332 B), 0x9bf9e0 (767 B);
//      client.dll:0x9171a0 (268 B), 0x9174a0 (367 B), 0x917b20 (788 B, 3 chunks),
//      0x917e40 (332 B), 0x917f90 (767 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
//                   /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/econ_item_socket_empty_g10.h"
#include "source2/econ_item_system.h"
#include "source2/econ_schema_map_elements.h"
#include "source2/tier1/fmtstr.h"
#include "econ_gcmessages.pb.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);

class IItemSocket {
public:
    virtual ~IItemSocket() {}
};

template <class T>
class TItemSocket : public IItemSocket {
public:
    // src: server.dll:0x9cbea0, client.dll:0x922f10
    void GetBaseImagePath(SocketDescString* pOut) const;

    T m_Proto;
};

class CItemSocket_Strange : public TItemSocket<CProtoItemSocket_Strange> {
public:
    virtual void GetImagePath(SocketDescString* pOut) const;
    virtual void GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};

class CItemSocket_Effect : public TItemSocket<CProtoItemSocket_Effect> {
public:
    virtual void GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};

class CItemSocket_Spectator : public TItemSocket<CProtoItemSocket_Spectator> {
public:
    virtual void GetLocalizedDesc(SocketDescString* pOut, LocalizeWrapper* pLoc) const;
    virtual void GetLocalizedDescPartner(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};

// server.dll:0x9bebf0, client.dll:0x9171a0 (268 B x2)
void CItemSocket_Strange::GetImagePath(SocketDescString* pOut) const {
    GetBaseImagePath(pOut);
    CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
    int idx = pSchema->m_mapKillEaterScoreTypes.Find(m_Proto.strange_type());
    const kill_eater_score_type_t* pEventType = (idx != pSchema->m_mapKillEaterScoreTypes.InvalidIndex())
        ? &pSchema->m_mapKillEaterScoreTypes.Element(idx) : nullptr;
    if (pEventType && pEventType->m_sUnk10.m_pString) {
        pOut->Set(pEventType->m_sUnk10.m_pString);
    }
}

// server.dll:0x9bf570 (3 chunks), client.dll:0x917b20 (3 chunks) (788 B x2)
void CItemSocket_Strange::GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }
    CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
    int idx = pSchema->m_mapKillEaterScoreTypes.Find(m_Proto.strange_type());
    const kill_eater_score_type_t* pScore = (idx != pSchema->m_mapKillEaterScoreTypes.InvalidIndex())
        ? &pSchema->m_mapKillEaterScoreTypes.Element(idx) : nullptr;
    if (!pScore) {
        return;
    }
    const char* pszTypeName = pScore->m_sTypeName.m_pString;
    if (!pszTypeName) {
        return;
    }
    char szVal[12] = {};
    uint32_t unVal = m_Proto.strange_value();
    if (!pScore->m_bUnk22_4) {
        FormatSocketCount(szVal, "%u", unVal);
    } else if ((unVal / 2) * 2 == unVal) {
        FormatSocketCount(szVal, "%u", unVal / 2);
    } else {
        FormatSocketCount(szVal, "%.1f", static_cast<float>(unVal) * 0.5f);
    }
    if (strcmp(pszToken, "Name") == 0) {
        const char* pszType = pLoc->FindSafe(pszTypeName);
        char szBuf[256];
        pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(pszToken), 1, pszType);
        pOut->Set(szBuf);
    } else {
        const char* pszType = pLoc->FindSafe(pszTypeName);
        char szBuf[256];
        pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(pszToken), 2, pszType, szVal);
        pOut->Set(szBuf);
    }
}

// server.dll:0x9beef0, client.dll:0x9174a0 (367 B x2)
void CItemSocket_Effect::GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }
    CFmtStr fmt("#Attrib_Particle%u", m_Proto.effect());
    const char* pszEffect = pLoc->FindSafe(fmt.Access());
    char szBuf[256];
    pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(pszToken), 1, pszEffect);
    pOut->Set(szBuf);
}

// server.dll:0x9bf890, client.dll:0x917e40 (332 B x2)
void CItemSocket_Spectator::GetLocalizedDesc(SocketDescString* pOut, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }
    char szCount[12] = {};
    FormatSocketCount(szCount, "%u", m_Proto.games_viewed());
    char szBuf[256];
    pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe("Econ_Socket_Spectator_Type"), 1, szCount);
    pOut->Set(szBuf);
}

// server.dll:0x9bf9e0, client.dll:0x917f90 (767 B x2)
void CItemSocket_Spectator::GetLocalizedDescPartner(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }
    char szPartnerName[128] = {};
    if (m_Proto.corporation_id() != 0) {
        CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
        uint32_t unID = m_Proto.corporation_id();
        auto* pMap = &pSchema->m_mapTeams;
        const ItemPartner_t* pPartner = nullptr;
        if (pMap) {
            int idx = pMap->FindKey(unID);
            if (pSchema->m_mapTeams.IsValidIndex(idx)) {
                pPartner = &pSchema->m_mapTeams.Element(idx);
            }
        }
        _V_strncpy(szPartnerName, pPartner ? pPartner->m_sName.String() : "", sizeof(szPartnerName));
    } else if (m_Proto.team_id() != 0) {
        CEconItemSchema* pSchema = ItemSystem()->GetItemSchema();
        uint32_t unID = m_Proto.team_id();
        auto* pMap = &pSchema->m_mapCorporations;
        const ItemPartner_t* pPartner = nullptr;
        if (pMap) {
            int idx = pMap->FindKey(unID);
            if (pSchema->m_mapCorporations.IsValidIndex(idx)) {
                pPartner = &pSchema->m_mapCorporations.Element(idx);
            }
        }
        _V_strncpy(szPartnerName, pPartner ? pPartner->m_sName.String() : "", sizeof(szPartnerName));
    }
    const char* pszPartner = pLoc->FindSafe(szPartnerName);
    char szBuf[256];
    pLoc->ConstructString(szBuf, sizeof(szBuf), pLoc->FindSafe(pszToken), 1, pszPartner);
    pOut->Set(szBuf);
}
