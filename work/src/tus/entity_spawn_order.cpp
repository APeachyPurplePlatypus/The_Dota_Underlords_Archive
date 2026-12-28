// The order in which the entities of a map are spawned: parents before children, then by the priority of the class name.
// src: public Source SDK game/server/mapentities.cpp (CompareSpawnOrder, ComputeSpawnHierarchyDepth_r, SortSpawnListByHierarchy,
//      g_pClassnameSpawnPriority) and public/stringregistry.cpp; str "func_wall", "scripted_sequence", "phys_hinge", ...
// /GL groups: the link puts g_pClassnameSpawnPriority into CStringRegistry::GetStringID instead of `this`.
// Real neighbours that do not match yet and have no row: SortSpawnListByHierarchy in both modules, CompareSpawnOrder in server.dll.
#define SOURCE2_NO_GLOBAL_DELETE // the registry goes to the sized operator delete (client.dll:0x705ab8)
#include <algorithm>
#include "source2/tier0_memalloc.h"
#ifdef CLIENT_DLL
#define CBaseEntity C_BaseEntity
#include "source2/client_entities.h"
#else
#include "source2/server_entities.h"
#endif
#include "source2/entity_spawner.h"
#include "source2/gameentitysystem.h"
#include "source2/fieldtype.h"
#include "source2/stringregistry.h"

// src: client.dll:0x705aca frees the list without a test for null
inline void __CRTDECL operator delete[](void* pMem) noexcept { g_pMemAlloc->Free(pMem); }

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) const char* nexttoken(char* token, const char* str, char sep);
extern "C" const char* strchr(const char* str, int ch);

extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue; // src: server.dll:0x12be988, client.dll:0x1190d60

static const uint32_t KEY_CLASSNAME = 0xc61b1c62u;  // string token of "classname"
static const uint32_t KEY_PARENTNAME = 0x45823469u; // string token of "parentname"
static const uint32_t KEY_TARGETNAME = 0x4137af6bu; // string token of "targetname"

// src: public Source SDK mapentities.h HierarchicalSpawn_t; the entity and its key values are an EntitySpawnInfo_t here
struct HierarchicalSpawn_t {
    int m_nDepth;
    int m_nOriginalIndex; // guess: name
    EntitySpawnInfo_t m_SpawnInfo;
};
static_assert(sizeof(HierarchicalSpawn_t) == 0x20, "HierarchicalSpawn_t size");

static CStringRegistry* g_pClassnameSpawnPriority = nullptr; // client.dll:0x118d678, server.dll:0x12b3848

// src: public Source SDK tier1/utldict.h; client.dll:0x94b970 (330 B). The header only declares it.
template <class T, class I>
void CUtlDict<T, I>::Purge() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

unsigned short CStringRegistry::AddString(const char* stringText, int stringID) {
    return m_pStringList->InsertWithDupes(stringText, stringID);
}

// guess: names of the three functions. src: the same search with the same null value is expanded in many functions: client.dll:0x5f43d0
// and 0x62f5c0 (client_info_visibility_box.h), server.dll:0x3bfc10 and 0x94b490 (server_entity_key_values.h). The string form is
// expanded here twice in client.dll:0x704fd0 and three times in 0x705170.
// The public SDK has the same layers as members, CEntityKeyValues::GetKeyValue and GetString (entity2/entitykeyvalues.h), over KeyValues3.
inline int FindEntityKeyValue(const CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash)
            return i;
    }
    return -1;
}

inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(const CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    return value.m_nType == FIELD_CSTRING ? static_cast<const char*>(value.m_pValue) : nullptr;
}

inline bool IsDormant(const CEntityInstance* pEntity) { return (pEntity->m_pEntity->m_flags >> 7) & 1; } // as in client.dll:0x2b2820

// client.dll:0x704fd0 (406 B); server.dll:0x746000 (799 B) does not match yet
static bool CompareSpawnOrder(const HierarchicalSpawn_t& ent1, const HierarchicalSpawn_t& ent2) {
    if (ent1.m_nDepth == ent2.m_nDepth) {
        if (g_pClassnameSpawnPriority) {
            const char* pClassname1 = GetEntityKeyValueString(ent1.m_SpawnInfo.m_pKeyValues, KEY_CLASSNAME);
            const char* pClassname2 = GetEntityKeyValueString(ent2.m_SpawnInfo.m_pKeyValues, KEY_CLASSNAME);
            int o1 = pClassname1 ? g_pClassnameSpawnPriority->GetStringID(pClassname1) : -1;
            int o2 = pClassname2 ? g_pClassnameSpawnPriority->GetStringID(pClassname2) : -1;
            if (o1 < o2)
                return false;
            if (o1 > o2)
                return true;
        }
        return ent1.m_nOriginalIndex < ent2.m_nOriginalIndex;
    }
    if (ent1.m_nDepth > ent2.m_nDepth)
        return false;
    return true;
}

// server.dll:0x746320, client.dll:0x705170 (652 B)
int CGameEntitySystem::ComputeSpawnHierarchyDepth_r(const CEntityKeyValues* pKeyValues, int nEntities, const EntitySpawnInfo_t* pInfo) {
    if (!pKeyValues)
        return 1;

    const char* pParentName = GetEntityKeyValueString(pKeyValues, KEY_PARENTNAME);
    if (!pParentName)
        return 1;

    char szToken[260]; // MAX_PATH; the frame leaves room for 257 to 272
    if (strchr(pParentName, ','))
        {
        nexttoken(szToken, pParentName, ',');
        pParentName = szToken;
    }

    const char* pName = GetEntityKeyValueString(pKeyValues, KEY_TARGETNAME);
    if (pName && !V_stricmp_fast(pName, pParentName))
        return 1;

    for (int i = 0; i < nEntities; ++i) {
        const char* pOtherName = GetEntityKeyValueString(pInfo[i].m_pKeyValues, KEY_TARGETNAME);
        if (pOtherName && !V_stricmp_fast(pOtherName, pParentName))
            return 1 + ComputeSpawnHierarchyDepth_r(pInfo[i].m_pKeyValues, nEntities, pInfo);
    }
    return 1;
}

// client.dll:0x705400, server.dll:0x7465b0 (1787 B), does not match yet
void CGameEntitySystem::SortSpawnListByHierarchy(int nEntities, EntitySpawnInfo_t* pInfo, int* pDepthCount, int* pEntitiesPerDepth) {
    *pDepthCount = 0;
    if (nEntities < 1)
        return;

    HierarchicalSpawn_t* pSpawnList = new HierarchicalSpawn_t[nEntities];
    for (int i = 0; i < nEntities; ++i) {
        CEntityInstance* pEntity = pInfo[i].m_pEntity ? pInfo[i].m_pEntity->m_pInstance : nullptr;
        if (pEntity && !IsDormant(pEntity))
            pSpawnList[i].m_nDepth = ComputeSpawnHierarchyDepth_r(pInfo[i].m_pKeyValues, nEntities, pInfo);
        else
            pSpawnList[i].m_nDepth = 1;
        pSpawnList[i].m_nOriginalIndex = i;
        pSpawnList[i].m_SpawnInfo = pInfo[i];
    }

    g_pClassnameSpawnPriority = new CStringRegistry;
    g_pClassnameSpawnPriority->AddString("func_wall", 10);
    g_pClassnameSpawnPriority->AddString("scripted_sequence", 9);
    g_pClassnameSpawnPriority->AddString("phys_hinge", 8);
    g_pClassnameSpawnPriority->AddString("phys_ballsocket", 8);
    g_pClassnameSpawnPriority->AddString("phys_slideconstraint", 8);
    g_pClassnameSpawnPriority->AddString("phys_constraint", 8);
    g_pClassnameSpawnPriority->AddString("phys_pulleyconstraint", 8);
    g_pClassnameSpawnPriority->AddString("phys_lengthconstraint", 8);
    g_pClassnameSpawnPriority->AddString("phys_ragdollconstraint", 8);
    g_pClassnameSpawnPriority->AddString("info_mass_center", 8);
    g_pClassnameSpawnPriority->AddString("prop_physics", 7);
    g_pClassnameSpawnPriority->AddString("prop_ragdoll", 7);

    std::sort(pSpawnList, pSpawnList + nEntities, CompareSpawnOrder);

    int nLastDepth = -1;
    int* pCount = pEntitiesPerDepth - 1;
    for (int i = 0; i < nEntities; ++i) {
        pInfo[i] = pSpawnList[i].m_SpawnInfo;
        if (nLastDepth != pSpawnList[i].m_nDepth) {
            nLastDepth = pSpawnList[i].m_nDepth;
            *++pCount = 0;
            ++*pDepthCount;
        }
        ++*pCount;
    }

    delete g_pClassnameSpawnPriority;
    delete[] pSpawnList;
    g_pClassnameSpawnPriority = nullptr;
}
