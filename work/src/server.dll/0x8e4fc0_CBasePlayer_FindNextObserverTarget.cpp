// src: RTTI (CBasePlayer, server.dll:0x8e4fc0) + Source SDK CBasePlayer::FindNextObserverTarget
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_index_lookup.h"

class CBasePlayerObserver : public CBasePlayer {
public:
    void GetNextObserverSearchStartPoint(int32_t* pStart, bool bReverse) {
        typedef void (*FnVE90)(CBasePlayerObserver*, int32_t*, bool);
        (*reinterpret_cast<FnVE90* const*>(this))[0xe90 / 8](this, pStart, bReverse);
    }

    bool IsValidObserverTarget(CBaseEntity* pTarget) {
        typedef bool (*FnVEA0)(CBasePlayerObserver*, CBaseEntity*);
        return (*reinterpret_cast<FnVEA0* const*>(this))[0xea0 / 8](this, pTarget);
    }

    CBaseEntity* FindNextObserverTarget(bool bReverse);
};

static inline CBasePlayer* FindPlayerByEntityIndex(CEntityIndex nPlayer) {
    if (!gpGlobals || nPlayer.Get() <= 0 || nPlayer.Get() > gpGlobals->m_nMaxClients)
        return nullptr;
    return ToBasePlayer(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer));
}

CBaseEntity* CBasePlayerObserver::FindNextObserverTarget(bool bReverse) {
    int32_t nStart;
    GetNextObserverSearchStartPoint(&nStart, bReverse);

    int32_t nCurrent = nStart;
    int32_t nDir = bReverse ? -1 : 1;

    do {
        CBaseEntity* pTarget = FindPlayerByEntityIndex(CEntityIndex(nCurrent));
        if (IsValidObserverTarget(pTarget)) {
            return pTarget;
        }

        nCurrent += nDir;
        if (nCurrent > gpGlobals->m_nMaxClients) {
            nCurrent = 1;
        } else if (nCurrent < 1) {
            nCurrent = gpGlobals->m_nMaxClients;
        }
    } while (nStart != nCurrent);

    return nullptr;
}
