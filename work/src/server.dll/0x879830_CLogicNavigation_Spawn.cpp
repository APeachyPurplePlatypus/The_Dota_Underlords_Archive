// src: RTTI (.?AVCLogicNavigation@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicNavigation 0x450 [2 fields], base CLogicalEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n", "Ignore", "Unknown nav property %s\n");
//      imp (tier0.dll!Warning, tier0.dll!V_stricmp_fast, tier0.dll!DevMsg);
//      public Source SDK game/server/logic_navigation.cpp (CLogicNavigation::Spawn).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                       // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);        // src: imp:tier0.dll!V_stricmp_fast
extern "C" __declspec(dllimport) void DevMsg(int level, const char* pMsg, ...);             // src: imp:tier0.dll!DevMsg

extern void EntityKeyValues_RemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);            // src: server.dll:0xb38390
extern void BaseEntity_Spawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);                    // src: server.dll:0x7d94a0
extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue;                         // src: server.dll:0x12be988

namespace {

inline const char* GetEntityClassname(const CBaseEntity* pEnt) {
    const char* pszClass = pEnt->m_pEntity->m_designerName;
    return pszClass ? pszClass : "";
}

inline int FindEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            return i;
        }
    }
    return -1;
}

inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

inline const char* GetEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    if (value.m_nType == 0x1E) {
        return static_cast<const char*>(value.m_pValue);
    }
    return nullptr;
}

} // namespace

class CLogicNavigation : public CLogicalEntity, public IEntityListener {
public:
    void Spawn(CEntityKeyValues* pKV); // src: server.dll:0x879830 (383 B)

    bool m_isOn;           // +0x448
    int32_t m_navProperty; // +0x44c
};
static_assert(offsetof(CLogicNavigation, m_isOn) == 0x448, "CLogicNavigation::m_isOn");
static_assert(offsetof(CLogicNavigation, m_navProperty) == 0x44c, "CLogicNavigation::m_navProperty");
static_assert(sizeof(CLogicNavigation) == 0x450, "CLogicNavigation size");

// server.dll:0x879830 (383 B)
void CLogicNavigation::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xB20E433Du)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", GetEntityClassname(this));
        EntityKeyValues_RemoveKey(pKV, 0xB20E433Du);
    }
    if (pKV->HasKey(0x158DE25Fu)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", GetEntityClassname(this));
        EntityKeyValues_RemoveKey(pKV, 0x158DE25Fu);
    }

    BaseEntity_Spawn(this, pKV);

    if (pKV->HasKey(0x313C5367u)) {
        const char* pszNavProp = GetEntityKeyValueString(pKV, 0x313C5367u);
        if (V_stricmp_fast(pszNavProp, "Ignore") == 0) {
            m_navProperty = 1;
        } else {
            DevMsg(1, "Unknown nav property %s\n", pszNavProp);
        }
    }
}
