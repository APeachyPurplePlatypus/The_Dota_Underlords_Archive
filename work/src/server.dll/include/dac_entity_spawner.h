#pragma once
// What DAC server code uses around the entity spawner of source2/entity_spawner.h: setters of the key values, the class by name,
// and the entity index of a combat unit.
// src: inline expansions in server.dll:0x39da30 and 0x2ae870

#include "../../../include/source2/entity_spawner.h"
#include "dac_modifier_events.h"
#include "../../../include/source2/server_dac_ability_cast.h"
#include "../../../include/source2/server_dac_underlord_thinker.h"
#include "../../../include/source2/server_entity_index_lookup.h"
#include "../../../include/source2/tier0/dbg.h"

extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore);
uint32_t MurmurHash2LowerCase(const char* pszKey, uint32_t nSeed); // src: server.dll:0xbdf690
extern bool g_bRegisterStringTokens;                              // src: server.dll:0x125b31c. guess: name

inline CUtlStringToken MakeStringToken(const char* pszName)
{
    CUtlStringToken token;
    token.m_nHashCode = MurmurHash2LowerCase(pszName, 0x31415926);
    if (g_bRegisterStringTokens)
        RegisterStringToken(token.m_nHashCode, pszName, false, true);
    return token;
}

CEntityClassInfo* FindEntityClass(CEntitySystem* pSystem, const char* pszName, CUtlString* pRealName); // src: server.dll:0xb25fe0

class CEntityKeyValuesGameSetters : public CEntityKeyValues {
public:
    template <typename T, int16_t kType>
    void SetScalarValue(CUtlStringToken key, const T& value); // src: work/src/tus/entity2_entitykeyvalues_setters.cpp
    template <typename T, int16_t kType>
    void SetPoolVectorValue(CUtlStringToken key, const T& value);
    void SetCStringValue(CUtlStringToken key, const char* pszValue);
};

inline CEntityKeyValuesGameSetters* GetSpawnerKeyValues(CEntityKeyValues* pKeyValues) { return static_cast<CEntityKeyValuesGameSetters*>(pKeyValues); }

// guess: name. The class name goes into the key values and decides the entity class (server.dll:0x2ae97f..0x2ae9d0)
template <typename T>
inline void SetSpawnerClassName(CEntitySpawner<T>& spawner, const char* pszClassName)
{
    CUtlStringToken token;
    token.m_nHashCode = 0xc61b1c62; // "classname"
    spawner.m_bUnk81 = true;
    GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetCStringValue(token, pszClassName);
    spawner.m_bUnk81 = false;
    spawner.m_pClassInfo = FindEntityClass(g_pEntitySystem, pszClassName, &spawner.m_sEntityName);
}

extern int g_nNextCombatEntityIndex; // src: server.dll:0x114e554. guess: name


#define DAC_SHAREDDEFS_CPP "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_shareddefs.cpp"

// AssertAt of tier0/dbg.h with the shipped expression text (CDACGameRules has no GetCurrentCombat() in our header yet)
#define AssertTextAt(_exp, _text, _file, _line) \
    do { \
        if (!(_exp)) { \
            static AssertSiteState_t s_AssertState; \
            static const AssertSiteInfo_t s_AssertInfo = { &s_AssertState, nullptr, _file, __FUNCTION__, _text, #_line, 0x14 }; \
            if (AssertMsg_ConditionFailed(&s_AssertInfo, "Assertion Failed in function %s():\n%s", __FUNCTION__, _text)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)

// src: str "AllocateCombatS2EntityIndex" (dac_shareddefs.cpp:122, 131), expanded in 0x39da30, 0x2ae870 and 0xc8ec0
inline int AllocateCombatS2EntityIndex()
{
    AssertTextAt(DACGameRules()->m_pRoundCombat, "DACGameRules()->GetCurrentCombat()", DAC_SHAREDDEFS_CPP, 122);
    int nIndex = g_nNextCombatEntityIndex++;
    CBaseEntity* pExistingEntity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
    AssertAt(!pExistingEntity, DAC_SHAREDDEFS_CPP, 131);
    return nIndex;
}
