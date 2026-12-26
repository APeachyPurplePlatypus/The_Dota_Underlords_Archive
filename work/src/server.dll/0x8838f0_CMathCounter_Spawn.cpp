// src: RTTI CMathCounter; str "Warning! Can't specify mins/maxs for point entities! (%s)\n";
//      schema CMathCounter (work/schemas/server.dll.json: sizeof 0x540, base CLogicalEntity 0x440);
//      public Source SDK game/server/logicentities.cpp CMathCounter::Spawn
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/server_entity_key_values.h"
#include "source2/entity_io.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// src: server.dll:0xb38390; guess: name (removes a key from CEntityKeyValues)
void RemoveEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash);
// src: server.dll:0x22dc00; guess: name (converts CEntityKeyValues entry to int32)
bool EntityKeyValueToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int* pOut);

// src: public Source SDK tier0/basetypes.h clamp macro
#define clamp(val, min, max) (((val) > (max)) ? (max) : (((val) < (min)) ? (min) : (val)))

inline int GetEntityKeyValueInt(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    int nVal = 0;
    EntityKeyValueToInt(&value, &nVal);
    return nVal;
}

class CMathCounter : public CLogicalEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // src: server.dll:0x8838f0

    float m_flMin;                             // +0x440
    float m_flMax;                             // +0x444
    bool m_bHitMin;                            // +0x448
    bool m_bHitMax;                            // +0x449
    bool m_bDisabled;                          // +0x44a
    CEntityOutputTemplate<float> m_OutValue;   // +0x450
    CEntityOutputTemplate<float> m_OnGetValue; // +0x478
    CEntityIOOutput m_OnHitMin;                // +0x4a0
    CEntityIOOutput m_OnHitMax;                // +0x4c8
    CEntityIOOutput m_OnChangedFromMin;        // +0x4f0
    CEntityIOOutput m_OnChangedFromMax;        // +0x518
};
static_assert(offsetof(CMathCounter, m_flMin) == 0x440, "CMathCounter::m_flMin");
static_assert(offsetof(CMathCounter, m_OutValue) == 0x450, "CMathCounter::m_OutValue");
static_assert(sizeof(CMathCounter) == 0x540, "CMathCounter size");

// server.dll:0x8838f0 (632 B)
void CMathCounter::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        RemoveEntityKeyValue(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        RemoveEntityKeyValue(pKV, 0x158de25fu);
    }

    CBaseEntity::Spawn(pKV);

    if (pKV->HasKey(0x934a9884u)) {
        m_OutValue.Init((float)GetEntityKeyValueInt(pKV, 0x934a9884u));
    }

    if (m_flMin > m_flMax) {
        float flTemp = m_flMax;
        m_flMax = m_flMin;
        m_flMin = flTemp;
    }

    if ((m_flMin != 0.0f) || (m_flMax != 0.0f)) {
        float flStartValue = clamp(m_OutValue.Get(), m_flMin, m_flMax);
        m_OutValue.Init(flStartValue);
    }
}
