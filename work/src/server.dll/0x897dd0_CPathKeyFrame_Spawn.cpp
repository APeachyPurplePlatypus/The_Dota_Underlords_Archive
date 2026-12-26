// src: RTTI .?AVCPathKeyFrame@@ slot 7; public Source SDK game/server/movement / pathcorner CPathKeyFrame::Spawn, SetKeyAngles.
#include "source2/server_path_keyframe.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
bool EntityKeyValues_HasKey(const CEntityKeyValues* pKeyValues, uint32_t nKey);      // src: server.dll:0xb38060
void EntityKeyValues_RemoveKey(CEntityKeyValues* pKeyValues, uint32_t nKey);         // src: server.dll:0xb38390
void Server_BaseEntitySpawn(CBaseEntity* pSelf, const CEntityKeyValues* pKeyValues); // src: server.dll:0x7d94a0
void AngleQuaternion(const QAngle& angles, float* pOut);                              // src: server.dll:0xb88b30

inline void RejectBoundsKey(CBaseEntity* pEntity, CEntityKeyValues* pKeyValues, uint32_t nKey) {
    if (EntityKeyValues_HasKey(pKeyValues, nKey)) {
        const char* pszName = pEntity->m_pEntity->m_designerName ? pEntity->m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        EntityKeyValues_RemoveKey(pKeyValues, nKey);
    }
}

inline void CPathKeyFrame::SetKeyAngles(QAngle angles) {
    m_Angles = angles;
    AngleQuaternion(m_Angles, m_qAngle);
}

// server.dll:0x897dd0 (316 B)
void CPathKeyFrame::Spawn(CEntityKeyValues* pKeyValues) {
    RejectBoundsKey(this, pKeyValues, 0xb20e433du);
    RejectBoundsKey(this, pKeyValues, 0x158de25fu);
    Server_BaseEntitySpawn(this, pKeyValues);

    m_Origin = m_pGameSceneNode->m_vecOrigin.m_vecValue;
    m_Angles = GetLocalAngles();
    SetKeyAngles(m_Angles);
}
