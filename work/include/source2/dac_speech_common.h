#pragma once
// What the client's and the server's CDAC_Speech share (dac_speech.h, server_dac_speech.h).
#include <stddef.h>
#include <stdint.h>

#include "response_types.h"
#include "tier1/utlvector.h"

// src: RTTI .?AV?$CUIEvent3@W4EDACResponseConcept@@HVUnderlordID_t@@@panorama@@; values from the string table
//      client.dll:0xe43a70 ("TLK_DAC_RECRUIT" .. "TLK_DAC_MONOLOGUE"). guess: enumerator spelling
enum EDACResponseConcept {
    k_EDACResponseConcept_Recruit = 0,
    k_EDACResponseConcept_RoundEnd = 1,
    k_EDACResponseConcept_RoundStart = 2,
    k_EDACResponseConcept_PutMeIn = 3,
    k_EDACResponseConcept_ItemSelect = 4,
    k_EDACResponseConcept_AbilityCast = 5,
    k_EDACResponseConcept_UnitDeath = 6,
    k_EDACResponseConcept_TalentSelect = 7,
    k_EDACResponseConcept_LevelUp = 8,
    k_EDACResponseConcept_MatchOver = 9,
    k_EDACResponseConcept_KnockoutPlayer = 10,
    k_EDACResponseConcept_PressPlay = 11,
    k_EDACResponseConcept_UnderlordSelect = 12,
    k_EDACResponseConcept_GameStart = 13,
    k_EDACResponseConcept_DBReturn = 14,
    k_EDACResponseConcept_Taunt = 15,
    k_EDACResponseConcept_Monologue = 16,
    k_EDACResponseConcept_Count = 17,
};

// src: RTTI .?AVIResponseFilter@@; public Source SDK responserules/response_types.h
class IResponseFilter {
public:
    virtual bool IsValidResponse(ResponseType_t type, const char* pszValue) = 0; // slot 0
};

// src: public Source SDK ai_speech.h ConceptHistory_t (response and time); here the response comes first (0x6cd650..0x6cd667:
//      element 0x1f8, response constructed at +0, time at +0x1f0). guess: name
struct ConceptHistory_t {
    CRR_Response m_response; // +0x000
    float m_flTimeSpoken = 0.0f; // +0x1f0 (0x6cd667)
};
static_assert(sizeof(ConceptHistory_t) == 0x1f8, "ConceptHistory_t size");
