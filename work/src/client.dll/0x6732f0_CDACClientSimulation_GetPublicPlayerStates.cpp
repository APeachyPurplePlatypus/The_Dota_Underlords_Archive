// src: RTTI (.?AVCDACClientSimulation@@, dac_client_simulation.h)
//      disasm (client.dll:0x6732f0, 339 B, 3-chunk CHAININFO)
//      called by CDACClientSimulation::FindPartnerState (client.dll:0x673450)
//      guess - CDACClientSimulation::GetPublicPlayerStates

#include "source2/dac_client_simulation.h"

CUtlVector<const CMsgPublicPlayerState*>& CDACClientSimulation::GetPublicPlayerStates(
    CUtlVector<const CMsgPublicPlayerState*>& vecPlayerStates) {
    vecPlayerStates.RemoveAll();
    for (int i = 0; i < m_mapPublicPlayerStates.MaxElement(); ++i) {
        if (m_mapPublicPlayerStates.IsValidIndex(i)) {
            vecPlayerStates.AddToTail(m_mapPublicPlayerStates[i]);
        }
    }
    return vecPlayerStates;
}
