// src: RTTI (.?AVC_Sprite@@, .?AVC_BaseModelEntity@@ in client.dll); schema C_Sprite m_nBrightness, m_flBrightnessDuration
// C_Sprite::GetBrightness (client.dll:0x89da20, 298 B, 3ch): current brightness, fading to m_nDestBrightness
#include <stddef.h>
#include <stdint.h>

#include "source2/client_sprite.h"

class C_SpriteBrightness : public C_Sprite {
public:
    int GetBrightness();
};
static_assert(sizeof(C_SpriteBrightness) == sizeof(C_Sprite), "size");

int C_SpriteBrightness::GetBrightness() {
    if (m_flBrightnessDuration != 0.0f) {
        if (m_flBrightnessTimeStart + m_flBrightnessDuration >= ReadClientCurTime()) {
            float flFrac = (ReadClientCurTime() - m_flBrightnessTimeStart) / m_flBrightnessDuration;
            return (int)(flFrac * (float)(m_nDestBrightness - m_nStartBrightness) + (float)m_nStartBrightness);
        }
    }
    return m_nBrightness;
}
