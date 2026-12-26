// src: RTTI (.?AVCSprite@@, .?AVCSpriteOriented@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sprite.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CSprite methods (2 RVAs / 435 B):
//   GetWorldSpaceBounds (0x967a40, 282 B), Use (0x9687a0, 153 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_sprite.h"

static int32_t s_nSpriteUpdateTransmitDepth; // src: server.dll:0x1298bdc

static inline void Sprite_VectorAdd(const Vector& a, const Vector& b, Vector& c) {
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    c.z = a.z + b.z;
}

static inline bool Sprite_ShouldToggle(int useType, int currentState) {
    if (useType != 3 && useType != 2) {
        if ((currentState && useType == 1) || (!currentState && useType == 0)) {
            return false;
        }
    }
    return true;
}

// server.dll:0x967a40 (282 B, slot 66)
void CSprite::GetWorldSpaceBounds(Vector* pMins, Vector* pMaxs) {
    float flScale = m_flSpriteScale * 0.5f;
    if (!m_bWorldSpaceScale) {
        float flH = static_cast<float>(m_nSpriteHeight);
        float flW = static_cast<float>(m_nSpriteWidth);
        flScale *= (flH > flW) ? flH : flW;
    }
    pMins->x = -flScale;
    pMins->y = -flScale;
    pMins->z = -flScale;
    pMaxs->x = flScale;
    pMaxs->y = flScale;
    pMaxs->z = flScale;

    Sprite_VectorAdd(*pMins, m_pGameSceneNode->GetAbsOrigin(), *pMins);
    Sprite_VectorAdd(m_pGameSceneNode->GetAbsOrigin(), *pMaxs, *pMaxs);
}

// server.dll:0x9687a0 (153 B, slot 114)
void CSprite::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    (void)pActivator;
    (void)pCaller;
    (void)value;
    int on = !IsEffectActive(0x20u);
    if (Sprite_ShouldToggle(useType, on)) {
        if (on) {
            SetEffects(static_cast<int>(m_fEffects | 0x20u));
            if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
                ++s_nSpriteUpdateTransmitDepth;
                UpdateTransmitState();
                --s_nSpriteUpdateTransmitDepth;
            }
            SetNextThink(-1.0f, nullptr);
        } else {
            TurnOn();
        }
    }
}
