// src: data description str "InputIncrement" / "Increment" (server.dll:0x8622b0); public Source SDK game/server/point_gamestats.cpp
// CPointGamestatsCounter::InputIncrement
#include "source2/server_entities.h"
#include "source2/server_gamestats.h"

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

// public Source SDK variant_t::Float
inline float VariantFloat(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<float>(value.m_dValue);
    return value.m_flValue;
}

class CPointGamestatsCounter : public CPointEntity {
public:
    void InputIncrement(inputdata_t& inputdata);

    CUtlSymbolLarge m_strStatisticName; // +0x440
    bool m_bDisabled;                   // +0x448
};

// server.dll:0x862650 (282 B)
void CPointGamestatsCounter::InputIncrement(inputdata_t& inputdata) {
    if (m_bDisabled)
        return;

    const char* pszStatisticName = m_strStatisticName.m_pString;
    if (!pszStatisticName) {
        CEntityIndex nIndex = GetEntityIndex();
        DevMsg(1, "CPointGamestatsCounter::InputIncrement:  No stat name specified for point_gamestats_counter @%f, %f, %f [ent index %d]\n",
               m_pGameSceneNode->GetAbsOrigin().x, m_pGameSceneNode->GetAbsOrigin().y, m_pGameSceneNode->GetAbsOrigin().z,
               nIndex.Get());
        return;
    }

    float flAmount = VariantFloat(inputdata.value);
    gamestats->Event_IncrementCountedStatistic(m_pGameSceneNode->GetAbsOrigin(), pszStatisticName, flAmount);
}
