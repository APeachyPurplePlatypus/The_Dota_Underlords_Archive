// The keyed lookups of an event definition.
// src: server.dll:0x1a0cd0, 0x1a0e00, 0x1a0f20; client.dll:0x695530, 0x695660, 0x695780

#include "../../include/source2/dac_item_event_definition.h"

DACChallengeConfig_t* CDACEventDefinition::FindChallengeConfig(uint16_t nChallenge, uint8_t nConfig) const {
    return m_mapChallengeConfigs.FindElement(static_cast<uint32_t>(nChallenge) << 16 | nConfig, nullptr);
}

EventChallengeSlot_t* CDACEventDefinition::FindChallengeSlot(EventChallengeSlotID_t nSlot) const {
    return m_mapChallengeSlots.FindElement(nSlot, nullptr);
}

EventCurrency_t* CDACEventDefinition::FindCurrency(EventCurrencyID_t nCurrency) const {
    return m_mapCurrencies.FindElement(nCurrency, nullptr);
}
