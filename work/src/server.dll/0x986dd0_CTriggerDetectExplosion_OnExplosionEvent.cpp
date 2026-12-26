// src: RTTI (.?AVCTriggerDetectExplosion@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_detect_explosion.h);
//      proto (work/protos/gen/te.pb.h: CMsgTEExplosion, work/protos/gen/networkbasetypes.pb.h: CMsgVector).
// Reconstructed Source 2 server CTriggerDetectExplosion::OnExplosionEvent (server.dll:0x986dd0, 227 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_detect_explosion.h"

struct CMsgVector {
    void* m_pVTable;          // +0x00
    void* m_pInternalData;    // +0x08
    uint32_t m_nHasBits;      // +0x10
    int32_t m_nCachedSize;    // +0x14
    float m_flX;              // +0x18
    float m_flY;              // +0x1c
    float m_flZ;              // +0x20
};

extern CMsgVector g_MsgVectorDefaultInstance; // src: server.dll:0x126aa00

struct CMsgTEExplosion {
    void* m_pVTable;           // +0x00
    void* m_pInternalData;     // +0x08
    uint32_t m_nHasBits;       // +0x10
    int32_t m_nCachedSize;     // +0x14
    const char* m_pEffectName; // +0x18
    CMsgVector* m_pOrigin;     // +0x20

    const CMsgVector& origin() const {
        return m_pOrigin != nullptr ? *m_pOrigin : g_MsgVectorDefaultInstance;
    }
};

static bool IsPointInCollisionBounds(const CCollisionProperty* pCol, const Vector& vecWorldPt) {
    Vector vecLocal;
    pCol->WorldToCollisionSpace(vecWorldPt, &vecLocal);
    return vecLocal.x >= pCol->OBBMins().x && vecLocal.x <= pCol->OBBMaxs().x &&
           vecLocal.y >= pCol->OBBMins().y && vecLocal.y <= pCol->OBBMaxs().y &&
           vecLocal.z >= pCol->OBBMins().z && vecLocal.z <= pCol->OBBMaxs().z;
}

// src: guess - server.dll:0x986dd0, explosion event listener registered in CTriggerDetectExplosion::Spawn
bool CTriggerDetectExplosion_OnExplosionEvent(CTriggerDetectExplosion* pSelf, const CMsgTEExplosion* pEvent) {
    const CMsgVector& msgOrigin = pEvent->origin();
    Vector vecOrigin(msgOrigin.m_flX, msgOrigin.m_flY, msgOrigin.m_flZ);
    if (IsPointInCollisionBounds(&pSelf->m_Collision, vecOrigin)) {
        pSelf->m_OnDetectedExplosion.FireOutput(pSelf, pSelf);
    }
    return false;
}
