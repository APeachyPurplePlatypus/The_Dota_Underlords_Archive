// src: RTTI .?AVCGlowOverlay@@ (client.dll vtable 0xe8bd00, slot 4 -> 0x862600 CalcBasis, 397 B).
// Body is the Source SDK game/client/glow_overlay.cpp CGlowOverlay::CalcBasis; this build adds
// vec3_origin (client.dll:0x111d0b0) where the SDK adds CurrentViewOrigin().
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "include/w182_mathlib_vector.h"

class CGlowSprite;

// SDK glow_overlay.h virtuals in declaration order (only CalcBasis is defined here).
class CGlowOverlay {
public:
    virtual ~CGlowOverlay();
    virtual bool Update();
    virtual void CalcSpriteColorAndSize(float flDot, CGlowSprite* pSprite, float* flHorzSize, float* flVertSize, Vector* vColor);
    virtual void CalcBasis(const Vector& vToGlow, float flHorzSize, float flVertSize, Vector& vBasePt, Vector& vUp, Vector& vRight);
    virtual void Draw(bool bCacheFullSceneState);
};

void CGlowOverlay::CalcBasis(
    const Vector& vToGlow,
    float flHorzSize,
    float flVertSize,
    Vector& vBasePt,
    Vector& vUp,
    Vector& vRight)
{
    const float flOverlayDist = 100;
    vBasePt = vec3_origin + vToGlow * flOverlayDist;

    vUp.Init(0, 0, 1);

    vRight = vToGlow.Cross(vUp);
    VectorNormalize(vRight);

    vUp = vRight.Cross(vToGlow);
    VectorNormalize(vUp);

    vRight *= flHorzSize;
    vUp *= flVertSize;
}
