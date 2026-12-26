// src: RTTI (.?AVC_SpriteRenderer@@, .?AVC_Sprite@@, .?AVC_LocalTempEntity@@ in client.dll)
//      public Source SDK game/client/c_sprite.cpp C_SpriteRenderer::GlowBlend (client.dll:0x80fd10, 218 B)
//      and C_Sprite::GlowBlend (client.dll:0x80fdf0, 215 B; C_SpriteRenderer subobject this -> m_flGlowProxySize at +0x54).
#include <math.h>
#include <stdint.h>

#include "source2/client_sprite.h"
#include "source2/glow_overlay.h"

// src: public Source SDK enginesprite.h CEngineSprite (m_width +0x04, m_height +0x08, m_left..m_up +0x80..+0x8c, sizeof 0xa0)
struct CEngineSprite {
    int32_t m_orientation;      // +0x00
    int32_t m_width;            // +0x04
    int32_t m_height;           // +0x08
    int32_t m_numFrames;        // +0x0c
    void* m_material[12];       // +0x10..+0x70
    float m_hudSpriteColor[3];  // +0x70..+0x7c
    float m_flAlpha;            // +0x7c
    float m_left;               // +0x80
    float m_right;              // +0x84
    float m_down;               // +0x88
    float m_up;                 // +0x8c
    float m_flOriginX;          // +0x90
    float m_flOriginY;          // +0x94
    float m_flScaleX;           // +0x98
    float m_flScaleY;           // +0x9c
};
static_assert(offsetof(CEngineSprite, m_left) == 0x80, "CEngineSprite::m_left");
static_assert(offsetof(CEngineSprite, m_up) == 0x8c, "CEngineSprite::m_up");
static_assert(sizeof(CEngineSprite) == 0xa0, "CEngineSprite size");

// src: public Source SDK c_pixel_visibility.h pixelvis_queryparams_t
struct pixelvis_queryparams_t {
    Vector position;      // +0x00
    float size;           // +0x0c
    float aspectRatio;    // +0x10
    float fadeTime;       // +0x14
    bool bProxySize;      // +0x18
    bool bUseCenter;      // +0x19
};
static_assert(offsetof(pixelvis_queryparams_t, size) == 0x0c, "pixelvis_queryparams_t::size");
static_assert(offsetof(pixelvis_queryparams_t, bProxySize) == 0x18, "pixelvis_queryparams_t::bProxySize");

extern float GlowBlend_Internal(const pixelvis_queryparams_t& params, void** pQueryHandle,
                                int rendermode, int renderfx, int alpha, float* pscale); // src: client.dll:0x80fb60

static inline float ComputeSpriteAspect(const CEngineSprite* psprite) {
    if (psprite) {
        float flHeight = fabsf(psprite->m_up - psprite->m_down);
        float flWidth = fabsf(psprite->m_right - psprite->m_left);
        if (flWidth != 0.0f && flHeight != 0.0f) {
            return flHeight / flWidth;
        }
    }
    return 1.0f;
}

// client.dll:0x80fd10 (218 B)
float C_SpriteRenderer_GlowBlend(C_SpriteRenderer* pSelf, const CEngineSprite* psprite,
                                 const Vector& entorigin, int rendermode, int renderfx,
                                 int alpha, float* pscale) {
    float flAspect = ComputeSpriteAspect(psprite);
    pixelvis_queryparams_t params;
    params.position = entorigin;
    params.size = 2.0f;
    params.aspectRatio = flAspect;
    params.fadeTime = 0.25f;
    params.bProxySize = true;
    params.bUseCenter = false;
    return GlowBlend_Internal(params, &pSelf->m_pRendererState0, rendermode, renderfx, alpha, pscale);
}

// C_Sprite's C_SpriteRenderer subobject layout (C_Sprite + 0x6e8): C_Sprite's own schema fields
// immediately follow C_SpriteRenderer (+0x18..+0x54), placing m_flGlowProxySize at +0x54.
class C_SpriteGlowRenderer : public C_SpriteRenderer {
public:
    void* m_hSpriteMaterial;             // +0x18 (C_Sprite +0x700)
    CBaseHandle m_hAttachedToEntity;     // +0x20 (C_Sprite +0x708)
    int32_t m_nAttachment;               // +0x24 (C_Sprite +0x70c)
    float m_flSpriteFramerate;           // +0x28 (C_Sprite +0x710)
    float m_flFrame;                     // +0x2c (C_Sprite +0x714)
    float m_flDieTime;                   // +0x30 (C_Sprite +0x718)
    uint32_t m_nAlign71C;                // +0x34 (C_Sprite +0x71c)
    void* m_pSpriteSceneObject;          // +0x38 (C_Sprite +0x720)
    int32_t m_nBrightness;               // +0x40 (C_Sprite +0x728)
    float m_flBrightnessDuration;        // +0x44 (C_Sprite +0x72c)
    float m_flSpriteScale;               // +0x48 (C_Sprite +0x730)
    float m_flScaleDuration;             // +0x4c (C_Sprite +0x734)
    bool m_bWorldSpaceScale;             // +0x50 (C_Sprite +0x738)
    float m_flGlowProxySize;             // +0x54 (C_Sprite +0x73c)

    float GlowBlend(const CEngineSprite* psprite, const Vector& entorigin, int rendermode,
                    int renderfx, int alpha, float* pscale);
};
static_assert(offsetof(C_SpriteGlowRenderer, m_flGlowProxySize) == 0x54, "C_SpriteGlowRenderer::m_flGlowProxySize");

// client.dll:0x80fdf0 (215 B)
float C_SpriteGlowRenderer::GlowBlend(const CEngineSprite* psprite, const Vector& entorigin,
                                      int rendermode, int renderfx, int alpha, float* pscale) {
    float flAspect = ComputeSpriteAspect(psprite);
    pixelvis_queryparams_t params;
    params.position = entorigin;
    params.size = m_flGlowProxySize;
    params.aspectRatio = flAspect;
    params.fadeTime = 0.25f;
    params.bProxySize = true;
    params.bUseCenter = false;
    return GlowBlend_Internal(params, &m_pRendererState0, rendermode, renderfx, alpha, pscale);
}
