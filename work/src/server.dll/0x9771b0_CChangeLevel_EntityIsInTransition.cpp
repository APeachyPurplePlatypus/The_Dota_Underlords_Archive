// src: public Source SDK game/server/triggers.cpp CChangeLevel::InTransitionVolume, FindLandmark, EntityIsInTransition;
//      str "trigger_transition", "info_landmark", "Can't find landmark %s\n".
#include "source2/server_change_level.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"
#include "source2/server_pvs_manager.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // tier0/dbg.h

#define FCAP_FORCE_TRANSITION 0x00000100 // guess: value; public Source SDK baseentity_shared.h
#define MAX_PVS_BYTES 0x200              // guess: name (public Source SDK: MAX_MAP_CLUSTERS/8)

bool EntityClassMatches(CEntityIdentity* pIdentity, const char* pszClassname); // src: server.dll:0xb152f0
bool TestEntityTriggerIntersection_Accurate(CBaseEntity* pTrigger, CBaseEntity* pEntity); // src: server.dll:0x9780b0; public Source SDK triggers.cpp
// src: server.dll:0x806340; public Source SDK collisionproperty.h CCollisionProperty::WorldSpaceSurroundingBounds
void CollisionProp_WorldSpaceSurroundingBounds(CCollisionProperty* pCollision, Vector* pVecMins, Vector* pVecMaxs);

inline bool FClassnameIs(CBaseEntity* pEntity, const char* szClassname) { return EntityClassMatches(pEntity->m_pEntity, szClassname); }

class CTriggerVolume : public CBaseModelEntity { // schema server.dll.json; the class of trigger_transition
public:
    CUtlSymbolLarge m_iFilterName; // +0x638
    CBaseHandle m_hFilter;         // +0x640
};
static_assert(offsetof(CTriggerVolume, m_hFilter) == 0x640, "CTriggerVolume::m_hFilter");

// The spawn group of an entity, 0 for one that is not in the entity list.
inline uint32_t GetWorldId(const CBaseEntity* pEntity) { return pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0; } // the identity word +0x34 is declared as m_nFlagsHigh

inline int ObjectCaps(CBaseEntity* pEntity) { return pEntity->GetHierarchyTransmitFlags(); } // as in 0x977550

inline int CChangeLevel::InTransitionVolume(CBaseEntity* pEntity, const char* pVolumeName) {
    if (ObjectCaps(pEntity) & FCAP_FORCE_TRANSITION)
        return 1;

    // If you're following another entity, follow it through the transition (weapons follow the player)
    pEntity = pEntity->GetRootMoveParent();

    int inVolume = 1; // Unless we find a trigger_transition, everything is in the volume
    if (!pVolumeName)
        return inVolume;

    CBaseEntity* pVolume = FindEntityByName(nullptr, pVolumeName);
    while (pVolume) {
        if (FClassnameIs(pVolume, "trigger_transition")) {
            CBaseFilter* pFilter = static_cast<CBaseFilter*>(EntityInstanceFromHandle(g_pEntityList, static_cast<CTriggerVolume*>(pVolume)->m_hFilter));
            if (pFilter && !pFilter->PassesFilter(pVolume, pEntity))
                return 0;

            if (TestEntityTriggerIntersection_Accurate(pVolume, pEntity)) // It touches one, it's in the volume
                return 1;

            inVolume = 0; // Found a trigger_transition, but I don't intersect it -- if I don't find another, don't go!
        }
        pVolume = FindEntityByName(pVolume, pVolumeName);
    }
    return inVolume;
}

inline CBaseEntity* CChangeLevel::FindLandmark(const char* pLandmarkName) {
    CBaseEntity* pentLandmark = FindEntityByName(nullptr, pLandmarkName);
    while (pentLandmark) {
        // Found the landmark
        if (FClassnameIs(pentLandmark, "info_landmark"))
            return pentLandmark;
        pentLandmark = FindEntityByName(pentLandmark, pLandmarkName);
    }
    Warning("Can't find landmark %s\n", pLandmarkName);
    return nullptr;
}

// server.dll:0x9771b0 (917 B)
bool CChangeLevel::EntityIsInTransition(CBaseEntity* pEntity) {
    if (!InTransitionVolume(pEntity, m_sLandmarkName.String()))
        return false;

    // look for a landmark entity
    CBaseEntity* pLandmark = FindLandmark(m_sLandmarkName.String());
    if (!pLandmark)
        return false;

    // Check to make sure the entity is in the landmark's PVS
    uint8_t pvs[MAX_PVS_BYTES];
    vis_info_t pvsInfo(pvs, sizeof(pvs));
    int clusterIndex = g_pPVSManager->GetClusterForOrigin(GetWorldId(this), pLandmark->m_pGameSceneNode->GetAbsOrigin());
    g_pPVSManager->GetPVSInfoForCluster(GetWorldId(this), clusterIndex, &pvsInfo);

    Vector vecSurroundMins, vecSurroundMaxs;
    if (!pEntity->GetCollisionProp()) {
        vecSurroundMins = pEntity->m_pGameSceneNode->GetAbsOrigin();
        vecSurroundMaxs = vecSurroundMins;
    } else {
        CollisionProp_WorldSpaceSurroundingBounds(pEntity->GetCollisionProp(), &vecSurroundMins, &vecSurroundMaxs);
    }
    return g_pPVSManager->CheckBoxInPVS(GetWorldId(this), vecSurroundMins, vecSurroundMaxs, pvsInfo);
}
