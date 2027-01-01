#pragma once
// src: public Source SDK game/server/ai_speech.h; RTTI .?AVCAI_Expresser@@ (vtable server.dll:0xf012a8, five slots); member names
//      and offsets from the data description of CAI_Expresser (server.dll:0x7aea20) and of ConceptHistory_t (0x65570).
#include <stddef.h>
#include <stdint.h>

#include "response_criteria_set.h"
#include "response_types.h"
#include "tier1/utldict.h"

class CAI_ExpresserSink;
struct CMultiplayerConcept;
class IRecipientFilter;
class CBaseFlex;
class CSchemaClassBinding;

struct ConceptHistory_t {
    float timeSpoken;        // +0x00
    CRR_Response m_response; // +0x08 public SDK name; the type from the destructor call in server.dll:0x7e3460
};
static_assert(sizeof(ConceptHistory_t) == 0x1f8, "ConceptHistory_t size");

class CAI_Expresser {
public:
    virtual bool Speak();                 // slot 0, server.dll:0x7b0f80; guess: name, the arguments are not studied
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 1, server.dll:0x7ad030; guess: name, returns the schema binding of the class
    virtual bool SpeakDispatchResponse(const CMultiplayerConcept& concept, CRR_Response& response,
                                       CResponseCriteriaSet& criteria, IRecipientFilter* filter); // slot 2, server.dll:0x7af390
    virtual void ExpresserSlot3();        // slot 3, server.dll:0xb2c80
    virtual void OnSpeechFinished();      // slot 4 (+0x20), server.dll:0x95180, with followups 0x7ade90; public SDK name, called at 0x943ddd

    ~CAI_Expresser(); // src: server.dll:0x7aedd0; not virtual (server.dll:0x44de50 calls it directly)

    // src: guess - server.dll:0x813bf0 forwards its concept to 0x7b02f0, which sets the speaker handle.
    bool SpeakConceptInternal(CMultiplayerConcept& concept, const char* modifiers, char* responseName,
                              size_t responseNameSize, IRecipientFilter* filter);
    void GatherCriteria(CResponseCriteriaSet& criteria, const CMultiplayerConcept& concept, const char* modifiers); // server.dll:0x7aeea0
    bool FindResponse(CRR_Response& response, const CMultiplayerConcept& concept, CResponseCriteriaSet& criteria); // server.dll:0x7b0410

    CBaseFlex* GetOuter() const { return m_pOuter; } // public SDK

    CAI_ExpresserSink* m_pSink;                    // +0x08
    CUtlDict<ConceptHistory_t, int> m_ConceptHistories; // +0x10 index type from the tree type name in server.dll
    float m_flStopTalkTime;                        // +0x40
    float m_flStopTalkTimeWithoutDelay;            // +0x44
    float m_flBlockedTalkTime;                     // +0x48
    int m_voicePitch;                              // +0x4c
    float m_flLastTimeAcceptedSpeak;               // +0x50
    bool m_bAllowSpeakingInterrupts;               // +0x54
    bool m_bConsiderSceneInvolvementAsSpeech;      // +0x55
    int m_nLastSpokenPriority;                     // +0x58
    CBaseFlex* m_pOuter;                           // +0x60
};
static_assert(offsetof(CAI_Expresser, m_flStopTalkTime) == 0x40, "CAI_Expresser::m_flStopTalkTime");
static_assert(sizeof(CAI_Expresser) == 0x68, "CAI_Expresser size");

// src: guess - server.dll:0x7b02f0 and 0x7b0630 both build the response directly after the gathered criteria.
struct SpeechCriteria {
    SpeechCriteria(CAI_Expresser& speaker, const CMultiplayerConcept& concept, const char* modifiers) {
        speaker.GatherCriteria(criteria, concept, modifiers);
    }

    CResponseCriteriaSet criteria;
};

struct SpeechResponseQuery : SpeechCriteria {
    SpeechResponseQuery(CAI_Expresser& speaker, const CMultiplayerConcept& concept, const char* modifiers)
        : SpeechCriteria(speaker, concept, modifiers) {}

    CRR_Response response;
};
