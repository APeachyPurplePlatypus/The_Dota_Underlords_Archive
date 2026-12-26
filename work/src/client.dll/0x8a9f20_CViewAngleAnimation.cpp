// src: RTTI (.?AVCViewAngleAnimation@@ in client.dll:0x8a9f20)
// Reconstructed CViewAngleAnimation methods: OnSpawn.

#include "../../include/source2/client_view_angle_animation.h"

void CViewAngleAnimation::OnSpawn(CEntityKeyValues* pKV) {
    ViewAngle_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    m_iFlags = 0;
    m_bFinished = true;
    g_ViewAngleThinkList.SetNextClientThink(GetEntityHandle(), 0, &ViewAngle_ClientThinkThunk, -1293.0f);
}
