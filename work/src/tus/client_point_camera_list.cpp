// src: RTTI .?AVC_PointCamera@@ (vtable client.dll:0xd67498, slots 7 and 10); public Source SDK 2013 game/client/c_point_camera.cpp
// Link-time (/GL) group with the real CSpawnGroupMgrGameSystem::GetWorldGroupId (client.dll:0x2caba0), which does not read `this`:
// the link drops the argument.
#include "../client.dll/include/w156_client_point_camera.h"
#include "../client.dll/0x2caba0_CSpawnGroupMgrGameSystem_GetWorldGroupId.cpp"

// src: public Source SDK 2013 game/client/c_baseentity.h C_EntityClassList; expanded in client.dll:0x28f370 and 0x28f3c1
template <class T>
class C_EntityClassList {
public:
    void Insert(T* pEntity) {
        pEntity->m_pNext = m_pClassList;
        m_pClassList = pEntity;
    }

    void Remove(T* pEntity) {
        T** pPrev = &m_pClassList;
        T* pCur = *pPrev;
        while (pCur) {
            if (pCur == pEntity) {
                *pPrev = pCur->m_pNext;
                return;
            }
            pPrev = &pCur->m_pNext;
            pCur = *pPrev;
        }
    }

    T* m_pClassList;
};

// src: public Source SDK 2013 networkvar.h CNetworkVarBase::Set; the client has no change callback (as in client_collision_property_dirty.cpp)
template <class T>
static inline const T& SetNetworkVar(T& member, const T& value) {
    if (member != value)
        member = value;
    return member;
}

C_EntityClassList<C_PointCamera> g_PointCameraList; // src: client.dll:0x1182570; public SDK name

static const uint32_t SF_CAMERA_START_OFF = 0x01; // public SDK name

// client.dll:0x28f300 (144 B)
void C_PointCamera::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    C_BaseEntity::SpawnFromKeyValues(pKV);
    Spawn(pKV);
    if (m_spawnflags & SF_CAMERA_START_OFF) {
        m_bIsOn = false;
    } else {
        m_bIsOn = true;
        SetNetworkVar(m_bActive, true);
    }
    // Cameras of another world group are not in the list.
    uint32_t hSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0; // +0x34, read as the spawn group here
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(hSpawnGroup);
    if (worldGroupId.m_nHashCode == 0)
        g_PointCameraList.Insert(this);
}

// client.dll:0x28f390 (114 B): UpdateOnRemove
void C_PointCamera::UpdateOnRemove() {
    C_BaseEntity::UpdateOnRemove();
    // Cameras of another world group are not in the list.
    uint32_t hSpawnGroup = m_pEntity ? m_pEntity->m_nFlagsHigh : 0; // +0x34, read as the spawn group here
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(hSpawnGroup);
    if (worldGroupId.m_nHashCode == 0)
        g_PointCameraList.Remove(this);
}
