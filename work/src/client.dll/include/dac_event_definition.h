#pragma once
// Event definition layout from the Underlords page (0xe2b40) and DPS chart (0x13d2a0).
#include "w181_dac_event_schema.h"
#include "source2/tier1/utlhashmap.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utlsymbol.h"

// src: guess - event currency progression, from the "playerStateLevel" calculation.
struct EventCurrencyDefinition {
    EventCurrencyID_t id;
    uint32_t maxBalance;
    uint32_t perLevel;
    uint8_t flags;
    uint8_t initialLevel;
    const char* name;
    uint32_t thresholdCount;
    const uint32_t* thresholds;

    uint32_t GetLevel(uint32_t balance) const {
        uint32_t amount = maxBalance < balance ? maxBalance : balance;
        if (thresholdCount) {
            uint32_t level = 0;
            const uint32_t* threshold = thresholds;
            while (level < thresholdCount && *threshold <= amount) {
                ++level;
                ++threshold;
            }
            return initialLevel + level;
        }
        return initialLevel + amount / perLevel;
    }
};

struct UnderlordIDLess {
    bool operator()(UnderlordID_t a, UnderlordID_t b) const { return a.m_Value < b.m_Value; }
};

// src: guess - event definition constructor 0x688b20. The 0x30 trees have
// root and free indices initialized to -1. The 0x58 hash maps initialize
// bucket bit vectors. Types of entries outside the underlord set are tentative.
class CDACEventDefinition {
public:
    const EventCurrencyDefinition* FindCurrency(EventCurrencyID_t id) const; // src: guess - client.dll:0x695780

    const EventCurrencyDefinition* FindCurrency(const char* name) const {
        for (int i = 0; i < m_Currencies.MaxElement(); ++i) {
            if (!m_Currencies.IsValidIndex(i))
                continue;
            const auto* currency = m_Currencies.Element(i);
            if (!V_stricmp_fast(currency->name ? currency->name : "", name))
                return currency;
        }
        return nullptr;
    }

    EventID_t m_nEventID;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    CUtlRBTree<int, int> m_Tree18;
    CUtlRBTree<int, int> m_Tree48;
    CUtlRBTree<int, int> m_Tree78;
    CUtlHashMap<int, int> m_MapA8;
    CUtlHashMap<int, int> m_Map100;
    CUtlRBTree<int, int> m_Tree158;
    CUtlRBTree<int, int> m_Tree188;
    CUtlRBTree<int, int> m_Tree1B8;
    CUtlRBTree<int, int> m_Tree1E8;
    CUtlRBTree<int, int> m_Tree218;
    CUtlHashMap<EventCurrencyID_t, EventCurrencyDefinition*> m_Currencies; // FindCurrency, 0x695780
    CUtlVector<int> m_List2A0;
    CUtlVector<int> m_List2B8;
    CUtlHashMap<int, int> m_Map2D0;
    CUtlRBTree<UnderlordID_t, int, UnderlordIDLess> m_Underlords;
};
static_assert(offsetof(CDACEventDefinition, m_Underlords) == 0x328, "underlord tree");

inline UnderlordID_t CDACEventSchema::GetSelectedUnderlord() const {
    UnderlordID_t selected = m_nSelectedUnderlord;
    const auto& available = m_pDefinition->m_Underlords;
    if (available.Find(selected) == available.InvalidIndex())
        return UnderlordID_t();
    return selected;
}
