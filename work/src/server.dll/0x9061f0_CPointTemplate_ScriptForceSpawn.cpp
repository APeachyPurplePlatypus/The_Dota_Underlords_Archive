// src: RTTI (.?AVCPointTemplate@@ in server.dll, COL off=0x0);
//      str ("ScriptForceSpawn" in script class description builder server.dll:0x4448f0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_template.h);
//      callees (server.dll:0x0b49a0 CGameSceneNode::UpdateWorldSpace, server.dll:0x905d80).
// Reconstructed Source 2 server CPointTemplate::ScriptForceSpawn (server.dll:0x9061f0, 108 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_template.h"

// src: guess - server.dll:0x905d80, spawns the template entity lump at a given origin and angles
void Server_PointTemplateSpawnAt(
    CPointTemplate* pSelf,
    const Vector& vecOrigin,
    const QAngle& angAngles,
    void* pSpawnKeyValues,
    CUtlAbstractDelegate callback);

// server.dll:0x9061f0 (108 B)
void CPointTemplate::ScriptForceSpawn() {
    Server_PointTemplateSpawnAt(
        this,
        m_pGameSceneNode->GetAbsOrigin(),
        m_pGameSceneNode->GetAbsAngles(),
        nullptr,
        CUtlAbstractDelegate());
}
