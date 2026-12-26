// src: RTTI (.?AVC_Sprite@@, .?AVC_BaseModelEntity@@ in client.dll); schema C_Sprite m_flSpriteScale, m_flScaleDuration
// C_Sprite scale getter (client.dll:0x89d870, 287 B, 3ch): current scale, blending to m_flDestScale
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_sprite.h"

float C_Sprite_GetScale(const C_Sprite* pSprite);

float C_Sprite_GetScale(const C_Sprite* pSprite) {
    if (pSprite->m_flScaleDuration != 0.0f) {
        if (pSprite->m_flScaleTimeStart + pSprite->m_flScaleDuration >= ReadClientCurTime()) {
            float flFrac = (ReadClientCurTime() - pSprite->m_flScaleTimeStart) / pSprite->m_flScaleDuration;
            return flFrac * (pSprite->m_flDestScale - pSprite->m_flStartScale) + pSprite->m_flStartScale;
        }
    }
    return pSprite->m_flSpriteScale;
}
