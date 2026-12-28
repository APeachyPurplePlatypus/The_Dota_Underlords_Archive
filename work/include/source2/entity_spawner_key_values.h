#pragma once
// What game code sets on an entity spawner before it spawns: key values by the hash of their name, and the class by name.
// src: work/src/tus/entity2_entitykeyvalues_setters.cpp (the recorded setters); expanded in server.dll:0x2ae870, 0x39da30, 0x8ec320

#include "entity_spawner.h"

CEntityClassInfo* FindEntityClass(CEntitySystem* pSystem, const char* pszName, CUtlString* pRealName); // src: server.dll:0xb25fe0

struct EKVVector3_t;
struct EKVQAngle_t;

class CEntityKeyValuesGameSetters : public CEntityKeyValues {
public:
    template <typename T, int16_t kType>
    void SetScalarValue(CUtlStringToken key, const T& value);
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
