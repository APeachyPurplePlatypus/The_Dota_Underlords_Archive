// src: public Source SDK game/client/c_recipientfilter.cpp
#include "source2/client_recipient_filter.h"

enum { MAX_SPLITSCREEN_PLAYERS = 1 };                             // the loop bound at client.dll:0x74396e
extern C_BasePlayer* s_pLocalPlayer[MAX_SPLITSCREEN_PLAYERS];     // src: Source SDK name; client.dll:0x11622d8

const int OBS_MODE_IN_EYE = 4; // src: public Source SDK shareddefs.h

inline C_BasePlayer* GetLocalPlayer() { return s_pLocalPlayer[0]; }

// Removes the local player when it is the given player or watches it through its eyes.
// client.dll:0x743810
void CRecipientFilter::RemoveRecipientOrSpectator(const C_BasePlayer* pPlayer) {
    C_BasePlayer* pLocalPlayer = GetLocalPlayer();
    if (!pLocalPlayer)
        return;
    if (pLocalPlayer == pPlayer || (pLocalPlayer->GetObserverMode() == OBS_MODE_IN_EYE && pLocalPlayer->GetObserverTarget() == pPlayer))
        RemoveRecipient(pLocalPlayer);
}
