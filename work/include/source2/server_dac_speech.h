#pragma once
// The server's CDAC_Speech, which picks the underlords' voice lines, and the game system that holds it.
// src: RTTI .?AVCDAC_Speech@@ (vtable server.dll:0xde5fc0, one slot; base .?AVIResponseFilter@@) and .?AVCDAC_SpeechSystem@@ (vtable
//      server.dll:0xde5e78; base .?AVCAutoGameSystem@@). The deleting destructor of the system (server.dll:0x333c30) destroys the
//      CDAC_Speech at +0x18 and frees 0x618 bytes. The members agree with the first 0x600 bytes of the client's class (dac_speech.h).
#include "dac_speech_common.h"
#include "entity_common.h"
#include "tier1/utlhashmaplarge.h"

class CDAC_Speech : public IResponseFilter {
public:
    // The destructor server.dll:0x333c80 is the implicit one (it does not store the vtable).

    bool IsValidResponse(ResponseType_t type, const char* pszValue) override; // src: server.dll:0x333740

    // guess: name, as on the client
    ConceptHistory_t* FindHistory(int eConcept, const char* pszResponse, int nHistoryKey); // src: server.dll:0x333990
    void RecordHistory(int eConcept, const CRR_Response* pResponse, int nHistoryKey);      // src: server.dll:0x333780

    // The value is 0x20 bytes: the vector and the last-spoken timestamp.
    struct ConceptHistoryList_t {
        CUtlVector<ConceptHistory_t> m_vecPlayed; // +0x00
        float m_flLastSpokenTime;                 // +0x18 guess: name (zeroed by CDAC_SpeechSystem::ClearHistory)
    };
    static_assert(sizeof(ConceptHistoryList_t) == 0x20, "CDAC_Speech::ConceptHistoryList_t size");

    CUtlHashMapLarge<int, ConceptHistoryList_t> m_mapHistory[k_EDACResponseConcept_Count]; // +0x008
    int32_t m_nCurrentConcept;     // +0x5e0 for the filter call
    int32_t m_nCurrentHistoryKey;  // +0x5e4
    CUtlVector<void*> m_vecUnk5E8; // +0x5e8 guess: element type (only destroyed in the code read)
};
static_assert(offsetof(CDAC_Speech, m_nCurrentConcept) == 0x5e0, "CDAC_Speech::m_nCurrentConcept");
static_assert(sizeof(CDAC_Speech) == 0x600, "CDAC_Speech size");

class CDAC_SpeechSystem : public CAutoGameSystem {
public:
    void ClearHistory(); // src: server.dll:0x333b60, client.dll:0x6cd6a0

    uint64_t m_nUnk10;    // +0x10 not read yet
    CDAC_Speech m_Speech; // +0x18 guess: name
};
static_assert(sizeof(CDAC_SpeechSystem) == 0x618, "CDAC_SpeechSystem size");
