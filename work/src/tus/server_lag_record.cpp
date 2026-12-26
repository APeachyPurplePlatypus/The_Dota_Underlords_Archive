// The records of the lag history: the constructor of a record, and the removal of a record from its list.
// src: see source2/server_lag_record.h; the stored type name CUtlLinkedList<struct LagRecord,__int64,1,__int64,class
//      CUtlFixedMemory<...>> (server.dll:0xf5a260); server.dll:0x8fadb0 calls both on the list of a player
#include "source2/server_lag_record.h"
#include "source2/tier1/utlfixedlinkedlist.h"

// server.dll:0x8f6c10 (517 B); the -1 is stored at 0x8f6ce2, before the body clears it
LagRecord::LagRecord() : m_masterSequence(-1) {
    m_fFlags = 0;
    m_vecOrigin.Init();
    m_vecAngles.Init();
    m_vecMinsPreScaled.Init();
    m_vecMaxsPreScaled.Init();
    m_flSimulationTime = -1.0f;
    m_masterSequence = 0;
    m_masterCycle = 0.0f;
    for (int i = 0; i < MAX_LAYER_RECORDS; ++i) {
        m_layerRecords[i].m_sequence = 0;
        m_layerRecords[i].m_cycle = 0.0f;
        m_layerRecords[i].m_weight = 0.0f;
        m_layerRecords[i].m_order = 0;
    }
    m_vecHitboxTransforms.RemoveAll();
}

// server.dll:0x907a80 (435 B)
template void CUtlFixedLinkedList<LagRecord>::Remove(intptr_t);
