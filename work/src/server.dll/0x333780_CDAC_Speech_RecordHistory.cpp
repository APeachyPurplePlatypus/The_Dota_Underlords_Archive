// src: RTTI (.?AVCDAC_Speech@@, server.dll); layout in work/include/source2/server_dac_speech.h;
//      globals gpGlobals (0x125e630, source2/server_entities.h);
//      callees 0xbd40c0 (CRR_Response::GetResponse), 0x333990 (CDAC_Speech::FindHistory),
//      0x376250 (CUtlHashMapLarge<int, ConceptHistoryList_t>::FindOrInsert),
//      0xbdc690 (UtlMemory_CalcNewAllocationCount), 0xbdc610 (CUtlMemory::Grow),
//      0xbd3ba0 (CRR_Response::CRR_Response), 0xbd3e60 (CRR_Response::operator=).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "source2/server_dac_speech.h"
#include "source2/server_entities.h"

namespace DACSpeechRecordDetail {

inline ConceptHistory_t* AddHistoryForKey(CDAC_Speech* pSpeech, int eConcept, int nHistoryKey)
{
    auto& mapHistory = pSpeech->m_mapHistory[eConcept];
    int idx = mapHistory.FindOrInsert(nHistoryKey);
    CDAC_Speech::ConceptHistoryList_t& list = mapHistory[idx];
    int iNew = list.m_vecPlayed.AddToTail();
    return &list.m_vecPlayed[iNew];
}

inline float GetSpeechCurTime()
{
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

} // namespace DACSpeechRecordDetail

// server.dll:0x333780 (525 B, 3 CHAININFO chunks)
// src: guess - records or updates the spoken timestamp for a response in m_mapHistory
void CDAC_Speech::RecordHistory(int eConcept, const CRR_Response* pResponse, int nHistoryKey)
{
    char szBuf[192];
    pResponse->GetResponse(szBuf, sizeof(szBuf));

    ConceptHistory_t* pEntry = FindHistory(eConcept, szBuf, nHistoryKey);
    if (pEntry) {
        pEntry->m_flTimeSpoken = DACSpeechRecordDetail::GetSpeechCurTime();
        return;
    }

    pEntry = DACSpeechRecordDetail::AddHistoryForKey(this, eConcept, nHistoryKey);
    if (pEntry) {
        pEntry->m_flTimeSpoken = DACSpeechRecordDetail::GetSpeechCurTime();
        pEntry->m_response = *pResponse;
    }
}
