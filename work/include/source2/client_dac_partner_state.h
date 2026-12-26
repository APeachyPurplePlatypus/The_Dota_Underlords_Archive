#pragma once
// CDACClientSimulation::FindPartnerState, the state of the other player of a duos team.
// src: client.dll:0x673450 is the one out-of-line copy (called by 0xd9250, 0x15eda0 and 0x67fc10); expanded in 0x681080, 0x159a40
//      and 0x1fbf20. So the shipped source has it inline. guess: name
// The includer defines CLIENT_DLL and adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include "source2/dac_client_player_states.h"
#include "source2/tier1/utlvector_fixedgrowable_compat.h"

// client.dll:0x673450
inline const CMsgPublicPlayerState* CDACClientSimulation::FindPartnerState(const CMsgPublicPlayerState* pPlayerState) {
    CUtlVectorFixedGrowableCompat<const CMsgPublicPlayerState*, 32> vecPlayerStates;
    GetPublicPlayerStates(vecPlayerStates);
    for (const CMsgPublicPlayerState* pOther : vecPlayerStates) {
        if (pOther->lobby_team() == pPlayerState->lobby_team() && pOther->player_slot() != pPlayerState->player_slot())
            return pOther;
    }
    return nullptr;
}
