// src: RTTI (.?AVCPVSFilter@@ : .?AVCRecipientFilter@@, vtable server.dll:0xef9dd0, base vtable 0xef0d48);
//      public Source SDK recipientfilter.h / recipientfilter.cpp (CPVSFilter::CPVSFilter(const Vector&),
//      CRecipientFilter::AddRecipientsByPVS, CRecipientFilter::AddAllPlayers).
// server.dll 0x7a8d90 (367 B): CPVSFilter::CPVSFilter(const Vector& origin).

#include "source2/server_recipient_filter.h"
#include "source2/server_pvs_filter.h"
#include "source2/interfaces/ivengineserver2.h"

CRecipientFilter::CRecipientFilter() {
    m_nNetworkBufType = -1;
    m_bInitMessage = false;
    m_Recipients.RemoveAll();
    m_bUsingPredictionRules = false;
    m_bIgnorePredictionCull = false;
}

void CRecipientFilter::AddAllPlayers() {
    m_Recipients.RemoveAll();
    for (int playerIndex = 1; playerIndex <= gpGlobals->m_nMaxClients; ++playerIndex) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(playerIndex);
        if (pPlayer) {
            AddRecipient(pPlayer);
        }
    }
}

void CRecipientFilter::AddRecipientsByPVS(const Vector& origin) {
    if (gpGlobals->m_nMaxClients == 1) {
        AddAllPlayers();
    } else {
        CPlayerBitVec playerBits;
        engine->Message_DetermineMulticastRecipients(false, origin, playerBits);
        AddPlayersFromBitMask(playerBits);
    }
}

CPVSFilter::CPVSFilter(const Vector& origin) {
    AddRecipientsByPVS(origin);
}
