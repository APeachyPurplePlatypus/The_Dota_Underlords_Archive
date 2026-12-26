#pragma once
#include "dac_gcmessages_client.pb.h"
#include "dac_event_definition.h"

inline uint32_t GetPlayerLevel() {
    auto schema = CDACEventSchema::GetActiveSchema();
    const auto& currency = schema->GetCurrency(schema->m_nLevelCurrencyID);
    if (schema->m_pDefinition) {
        auto def = schema->m_pDefinition->FindCurrency(schema->m_nLevelCurrencyID);
        if (def)
            return def->GetLevel(currency.balance());
    }
    return 0;
}
