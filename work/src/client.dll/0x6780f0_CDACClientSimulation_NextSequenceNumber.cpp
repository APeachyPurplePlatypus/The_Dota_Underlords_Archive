// src: RTTI CDACClientSimulation
// src: guess - advance the sequence number, seeding it from the local player's state.
#include "source2/dac_client_player_states.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

uint64_t CDACClientSimulation::NextSequenceNumber()
{
    if (!m_nSequenceNumber) {
        PlayerSlot_t slot = GetLocalPlayerSlot();
        int index = m_mapPublicPlayerStates.Find(slot);
        if (index == m_mapPublicPlayerStates.InvalidIndex())
            return 0;
        const auto* state = m_mapPublicPlayerStates.Element(index);
        if (!state)
            return 0;
        m_nSequenceNumber = state->sequence_number();
    }
    return ++m_nSequenceNumber;
}
