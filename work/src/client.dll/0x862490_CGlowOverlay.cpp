// src: RTTI .?AVCGlowOverlay@@ (client.dll vtable 0xe8bd00); public Source SDK 2013 game/client/glow_overlay.cpp
//   CGlowOverlay::CalcSpriteColorAndSize 0x862490 (359 B; slot 3)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <math.h>
#include "../../include/source2/glow_overlay.h"
#include "../../include/source2/mathlib_vector_inlines.h"

#define DEG2RAD(x) ((float)(x) * (float)(3.14159265358979323846f / 180.f))

// How far (in dot product terms) the glow shows around the view direction.
const float g_flOverlayRange = cos(DEG2RAD(40)); // SDK value; 0.766044 @ 0xecfba8

// client.dll:0x862490 (359 B)
void CGlowOverlay::CalcSpriteColorAndSize(float flDot, CGlowSprite* pSprite, float* flHorzSize, float* flVertSize, Vector* vColor) {
    // The overlay is largest and completely translucent at g_flOverlayRange.
    // When the dot is 1, then it's smaller and opaque
    *flHorzSize = RemapValClamped(flDot, g_flOverlayRange, 1.0f, pSprite->m_flHorzSize * 150, pSprite->m_flHorzSize * 70);
    *flVertSize = RemapValClamped(flDot, g_flOverlayRange, 1.0f, pSprite->m_flVertSize * 150, pSprite->m_flVertSize * 70);
    *vColor = pSprite->m_vColor * (RemapValClamped(flDot, g_flOverlayRange, 1.0f, 0, 1) * m_flGlowObstructionScale);
}
