#pragma once
// CDAC_Speech, the client object that picks and plays the underlords' voice lines.
// src: RTTI .?AVCDAC_Speech@@ (vtable client.dll:0xe43918, one slot; base .?AVIResponseFilter@@); the one object is
//      client.dll:0x10af378 (atexit destructor 0xc784a0 -> 0x6cd7c0, whose member order gives the layout).
//      Earlier headers called this object g_DacPostGameManager and CDACUnderlordSpeaker.
#include <stddef.h>
#include <stdint.h>

#include "dac_shareddefs.h" // UnderlordID_t
#include "dac_speech_common.h"
#include "response_criteria_set.h"
#include "response_types.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlvector.h"

class CDAC_UI_UnderlordScenePanel;
class CMsgIndividualPostMatchStats;
class C_DAC_Underlord;

extern const char* g_ppszDACResponseConcepts[k_EDACResponseConcept_Count]; // src: client.dll:0xe43a70; guess: name

class CDAC_Speech : public IResponseFilter {
public:
    // The destructor client.dll:0x6cd7c0 is the implicit one (it does not store the vtable).

    bool IsValidResponse(ResponseType_t type, const char* pszValue) override; // src: client.dll:0x6cd2f0

    // guess: method names from here on
    void SetCurrentPanel(CDAC_UI_UnderlordScenePanel* pPanel); // src: client.dll:0x6ca7f0 (moves the panel to the end of the list)
    C_DAC_Underlord* GetCurrentUnderlord();                    // src: client.dll:0x6ca990
    // nHistoryKey: key of the played-response map of the concept (99 at the end of a match)
    void SpeakResponse(CResponseCriteriaSet& criteria, int nPriority, int nHistoryKey, int eConcept, UnderlordID_t underlordID); // src: client.dll:0x6cad40
    bool SpeakLocalPlayerConcept(int eConcept);                                    // src: client.dll:0x6cc5b0
    void SpeakMatchOver(const CMsgIndividualPostMatchStats& stats);                // src: client.dll:0x6cc7a0
    bool SpeakConcept(EDACResponseConcept eConcept, int nHistoryKey, UnderlordID_t underlordID); // src: client.dll:0x6cc910 (also the handler of an event with these
                                                                                                 //      three argument types, registered at 0x17a96c)
    ConceptHistory_t* FindHistory(int eConcept, const char* pszResponse, int nHistoryKey); // src: client.dll:0x6cd3a0

    ConceptHistory_t* AddHistory(int eConcept); // src: client.dll:0x6cd550 (always under key 0)
    void StopSpeaking();                        // src: client.dll:0x6caa60
    bool IsSpeaking();                          // src: client.dll:0x6cab80

    // The value is 0x20 bytes: the vector and one 8-byte member that is not read yet.
    struct ConceptHistoryList_t {
        CUtlVector<ConceptHistory_t> m_vecPlayed; // +0x00
        uint64_t m_nUnk18;                        // +0x18 not read yet
    };

    CUtlHashMapLarge<int, ConceptHistoryList_t> m_mapHistory[k_EDACResponseConcept_Count]; // +0x008
    int32_t m_nCurrentConcept;                             // +0x5e0 set by 0x6cad40 for the filter call
    int32_t m_nCurrentHistoryKey;                          // +0x5e4
    CUtlVector<void*> m_vecUnk5E8;                         // +0x5e8 guess: element type (only destroyed in the code read)
    int32_t m_nUnk600;                                     // +0x600 not read yet
    int32_t m_nUnk604;                                     // +0x604 not read yet
    int32_t m_nCurrentPriority;                            // +0x608 compared with the priority argument (0x6cb18d)
    CUtlVector<CDAC_UI_UnderlordScenePanel*> m_vecPanels;  // +0x610 the last one speaks
    bool m_bUnk628;                                        // +0x628 tested before the debug output of 0x6cad40
};
static_assert(offsetof(CDAC_Speech, m_nCurrentConcept) == 0x5e0, "CDAC_Speech::m_nCurrentConcept");
static_assert(offsetof(CDAC_Speech, m_vecPanels) == 0x610, "CDAC_Speech::m_vecPanels");
static_assert(offsetof(CDAC_Speech, m_bUnk628) == 0x628, "CDAC_Speech::m_bUnk628");

extern CDAC_Speech g_DACSpeech; // src: client.dll:0x10af378; guess: name
