// src: public Source SDK responserules/runtime/response_types_internal.h ParserResponse::operator= (server.dll:0xbd99b0); embeds schema ResponseParams (+0x00) and ResponseFollowup (+0x20) from response_types.h
#include <stddef.h>
#include <stdint.h>
#include "source2/response_types_internal.h"

// src: guess - server.dll:0xbd7c10, returns the pooled copy of a string (null stays null, "" maps to a shared empty).
const char* PoolResponseString(const char* pszString);

ParserResponse& ParserResponse::operator=(const ParserResponse& src) {
    if (this == &src)
        return *this;

    weight = src.weight;
    type = src.type;
    value = PoolResponseString(src.value);
    depletioncount = src.depletioncount;
    first = src.first;
    last = src.last;
    params = src.params;
    m_followup.followup_concept = PoolResponseString(src.m_followup.followup_concept);
    m_followup.followup_contexts = PoolResponseString(src.m_followup.followup_contexts);
    m_followup.followup_target = PoolResponseString(src.m_followup.followup_target);
    m_followup.followup_entityioinput = PoolResponseString(src.m_followup.followup_entityioinput);
    m_followup.followup_entityiotarget = PoolResponseString(src.m_followup.followup_entityiotarget);
    m_followup.followup_delay = src.m_followup.followup_delay;
    m_followup.followup_entityiodelay = src.m_followup.followup_entityiodelay;
    return *this;
}
