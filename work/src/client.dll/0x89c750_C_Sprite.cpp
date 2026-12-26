// src: RTTI (.?AVC_Sprite@@, .?AVC_BaseModelEntity@@, .?AVC_SpriteRenderer@@ in client.dll)
//      schema (work/schemas/client.dll.json C_Sprite, sizeof 2072)
// Reconstructed Source 2 C_Sprite method (client.dll, 1 RVA / +282 B):
//   ComputeWorldSpaceSurroundingBox (0x89d280, 282 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_sprite.h"

// client.dll:0x89d280 (282 B)
void C_Sprite::ComputeWorldSpaceSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs) {
    float flRadius = m_flSpriteScale * 0.5f;
    if (!m_bWorldSpaceScale) {
        float flH = static_cast<float>(m_engineSprite.m_nHeight);
        float flW = static_cast<float>(m_engineSprite.m_nWidth);
        float flMaxDim = (flH > flW) ? flH : flW;
        flRadius *= flMaxDim;
    }
    float flNegRadius = -flRadius;
    pVecWorldMins->x = flNegRadius;
    pVecWorldMins->y = flNegRadius;
    pVecWorldMins->z = flNegRadius;
    pVecWorldMaxs->x = flRadius;
    pVecWorldMaxs->y = flRadius;
    pVecWorldMaxs->z = flRadius;

    const Vector& vOriginA = m_pGameSceneNode->GetAbsOrigin();
    pVecWorldMins->x += vOriginA.x;
    pVecWorldMins->y = vOriginA.y + pVecWorldMins->y;
    pVecWorldMins->z = vOriginA.z + pVecWorldMins->z;

    const Vector& vOriginB = m_pGameSceneNode->GetAbsOrigin();
    pVecWorldMaxs->x = vOriginB.x + pVecWorldMaxs->x;
    pVecWorldMaxs->y = vOriginB.y + pVecWorldMaxs->y;
    pVecWorldMaxs->z = vOriginB.z + pVecWorldMaxs->z;
}
