// src: RTTI, vtable slots 0 (deleting destructor) and 1 (Parse) of the asset modifier classes, server.dll and client.dll;
//      keys "day_night", "scale_size", "weather_type", "strange_type", "control_point", "offset", "level", "value".
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_asset_modifier_types.h"

// server.dll:0x9d7df0, client.dll:0x8d9700
void CHudSkinModifier::Parse(KeyValues* pDefinition) {
    m_bDayNight = V_stricmp_fast(m_sModifier.Get(), "day_night") == 0;
}

// server.dll:0x9d8680, client.dll:0x8da510
void CEntityScaleModifier::Parse(KeyValues* pDefinition) {
    m_flScaleSize = m_pKV->GetFloat("scale_size", 0.0f);
}

// server.dll:0x9d8ec0, client.dll:0x8da5c0
void CWeatherModifier::Parse(KeyValues* pDefinition) {
    m_nWeatherType = m_pKV->GetInt("weather_type", 0);
}

// server.dll:0x9d9270, client.dll:0x8d9aa0
void CStrangeControlPointModifier::Parse(KeyValues* pDefinition) {
    m_nStrangeType = m_pKV->GetInt("strange_type", 0);
    m_nControlPoint = m_pKV->GetInt("control_point", 0);
}

// server.dll:0x9d94e0, client.dll:0x8db2b0
void CHealthBarModifier::Parse(KeyValues* pDefinition) {
    m_nOffset = m_pKV->GetInt("offset", 0);
}

// server.dll:0x9d97f0, client.dll:0x8db510
void CArcanaLevelModifier::Parse(KeyValues* pDefinition) {
    m_nLevel = m_pKV->GetInt("level", 0);
}

// server.dll:0x9d98d0, client.dll:0x8db5c0
void CNamedValueModifier::Parse(KeyValues* pDefinition) {
    m_nValue = m_pKV->GetInt("value", 0);
    m_flValue = m_pKV->GetFloat("value", 0.0f);
}

// The factories (recorded from econ_asset_modifier_factories.cpp) create the classes whose deleting destructor is bound here:
// server.dll 0x9d7c50, 0x9d7b30, 0x9d80b0, 0x9d84b0, 0x9d9330; client.dll 0x8d93c0, 0x8d94e0, 0x8dab00, 0x8da3e0, 0x8db180.
// Classes of one size without members of their own are folded: CAnnouncerModifier stands for the 0x30-byte ones.
template <class T>
CAssetModifier* CreateAssetModifier(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority) {
    T* pModifier = new T(pKV, pDefinition, bParseCriteria, nMinPriority);
    if (pModifier)
        pModifier->Parse(pDefinition);
    return pModifier;
}
template CAssetModifier* CreateAssetModifier<CAnnouncerModifier>(KeyValues*, KeyValues*, bool, int);
template CAssetModifier* CreateAssetModifier<CEntityScaleModifier>(KeyValues*, KeyValues*, bool, int);
template CAssetModifier* CreateAssetModifier<CParticleCombined>(KeyValues*, KeyValues*, bool, int);
template CAssetModifier* CreateAssetModifier<CEntityClientsideModelModifier>(KeyValues*, KeyValues*, bool, int);
template CAssetModifier* CreateAssetModifier<CPetModifier>(KeyValues*, KeyValues*, bool, int);
