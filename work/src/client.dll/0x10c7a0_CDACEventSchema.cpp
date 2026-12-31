#include "dac_gcmessages_client.pb.h"
#include "include/dac_event_definition.h"
#include "source2/client_event_data_cache.h"
#include "source2/dac_event_definitions.h"

extern CEventDataCache g_EventDataCache; // src: client.dll:0x10a8970
extern int g_nSuppressEventRequest; // src: guess - client.dll:0x11573a4 gates the initial cache request

// src: str - CDACEventSchema::Initialize constructs one schema for each event.
CDACEventSchema::CDACEventSchema(EventID_t nEventId)
    : m_unEventID(nEventId), m_pDefinition(nullptr), m_nMaxLevel(0)
{
    m_DefaultEventInfo.set_event_id(nEventId.m_nValue);
    m_pDefinition = GetEventDefinition(nEventId);
    if (!m_pDefinition)
        return;

    if (const auto* points = m_pDefinition->FindCurrency("event_points")) {
        m_nLevelCurrencyID = points->id;
        m_nMaxLevel = points->GetLevel(points->maxBalance);
    }
    if (const auto* keys = m_pDefinition->FindCurrency("city_key"))
        m_nCityKeyCurrencyID = keys->id;
    if (const auto* prestige = m_pDefinition->FindCurrency("city_prestige"))
        m_nCurrencyID = prestige->id;

    if (!g_nSuppressEventRequest) {
        EventDataCacheKey_t key{g_unLocalAccountID, m_unEventID.m_nValue};
        g_EventDataCache.RequestCurrentData(key);
    }
}
