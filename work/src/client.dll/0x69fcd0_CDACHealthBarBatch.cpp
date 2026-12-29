// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\dac\dac_healthbars.cpp" (client.dll:0xe3da70);
//      CDACHealthBarBatch geometry batching methods (client.dll:0x69fcd0..0x6a654c, called from client.dll:0x69d383)
//      Uses explicit CUtlMemory::Grow(1) inline expansion because tier1/utlvector.h omits FORCEINLINE on AddToTail.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/color.h"
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

struct HealthBarVertex_t { // guess: name
    Vector m_vPos;   // +0x00
    Vector2D m_vUV;  // +0x0c
    Color m_Color;   // +0x14
};
static_assert(sizeof(HealthBarVertex_t) == 0x18, "HealthBarVertex_t size");

// VTEX SheetSequenceImage_t UV bounds (loaded via GetTextureSheet, client.dll:0x69c250)
struct HealthBarSprite_t { // guess: name
    Vector2D m_vCroppedMin;   // +0x00
    Vector2D m_vCroppedMax;   // +0x08
    Vector2D m_vUncroppedMin; // +0x10
    Vector2D m_vUncroppedMax; // +0x18
};
static_assert(sizeof(HealthBarSprite_t) == 0x20, "HealthBarSprite_t size");

class CDACHealthBarBatch { // guess: name
public:
    CUtlVector<HealthBarVertex_t> m_vecSolidVertices;    // +0x00 // guess: name
    CUtlVector<HealthBarVertex_t> m_vecTexturedVertices; // +0x18 // guess: name
    CUtlVector<HealthBarVertex_t> m_vecLineVertices;     // +0x30 // guess: name

    void AddLine(const Vector2D& vStart, const Vector2D& vEnd, const Color& color);                                  // src: client.dll:0x69fcd0 // guess: name
    void AddSolidQuad(const Vector2D& vPos, const Vector2D& vSize, const Color& color);                              // src: client.dll:0x69ff20 // guess: name
    void AddTexturedQuad(const Vector2D& vPos, const Vector2D& vSize, const HealthBarSprite_t* pSprite, const Color& color); // src: client.dll:0x6a0580 // guess: name
    void AddBeveledRectOutline(const Vector2D& vPos, const Vector2D& vSize, const Color& color);                     // src: client.dll:0x6a1780 // guess: name
    void AddDropShadow(const Vector2D& vPos, const Vector2D& vSize, float flOpacity, float flShadowSize);            // src: client.dll:0x6a4140 // guess: name
};
static_assert(offsetof(CDACHealthBarBatch, m_vecSolidVertices) == 0x00, "m_vecSolidVertices");
static_assert(offsetof(CDACHealthBarBatch, m_vecTexturedVertices) == 0x18, "m_vecTexturedVertices");
static_assert(offsetof(CDACHealthBarBatch, m_vecLineVertices) == 0x30, "m_vecLineVertices");

#define PUSH_SOLID_XY(vec, px, py, col)                                      \
    do {                                                                     \
        float _x = (px), _y = (py);                                          \
        int _i = (vec).m_Size;                                               \
        if (_i == (vec).m_Memory.NumAllocated())                             \
            (vec).m_Memory.Grow(1);                                          \
        ++(vec).m_Size;                                                      \
        HealthBarVertex_t& _vtx = (vec).m_Memory[_i];                        \
        _vtx.m_vPos = Vector(_x, _y, 0.0f);                                  \
        _vtx.m_Color.SetColor((col).r(), (col).g(), (col).b(), (col).a());   \
        _vtx.m_vUV.x = 0.0f;                                                 \
        _vtx.m_vUV.y = 0.0f;                                                 \
    } while (0)

#define PUSH_TEX_XY(vec, px, py, pu, pv, col)                                \
    do {                                                                     \
        float _u = (pu), _v = (pv), _x = (px), _y = (py);                    \
        int _i = (vec).m_Size;                                               \
        if (_i == (vec).m_Memory.NumAllocated())                             \
            (vec).m_Memory.Grow(1);                                          \
        ++(vec).m_Size;                                                      \
        HealthBarVertex_t& _vtx = (vec).m_Memory[_i];                        \
        _vtx.m_vPos = Vector(_x, _y, 0.0f);                                  \
        _vtx.m_Color.SetColor((col).r(), (col).g(), (col).b(), (col).a());   \
        _vtx.m_vUV.x = _u;                                                   \
        _vtx.m_vUV.y = _v;                                                   \
    } while (0)

#define PUSH_SHADOW_VAL(p, col)                                              \
    do {                                                                     \
        Vector2D _p = (p);                                                   \
        int _i = m_vecSolidVertices.m_Size;                                  \
        if (_i == m_vecSolidVertices.m_Memory.NumAllocated())                \
            m_vecSolidVertices.m_Memory.Grow(1);                             \
        ++m_vecSolidVertices.m_Size;                                         \
        HealthBarVertex_t& _v = m_vecSolidVertices.m_Memory[_i];             \
        _v.m_vPos = Vector(_p.x, _p.y, 0.0f);                                \
        _v.m_Color.SetColor((col).r(), (col).g(), (col).b(), (col).a());     \
        _v.m_vUV.x = 0.0f;                                                   \
        _v.m_vUV.y = 0.0f;                                                   \
    } while (0)

#define PUSH_SHADOW_REF(p, col)                                              \
    do {                                                                     \
        int _i = m_vecSolidVertices.m_Size;                                  \
        if (_i == m_vecSolidVertices.m_Memory.NumAllocated())                \
            m_vecSolidVertices.m_Memory.Grow(1);                             \
        ++m_vecSolidVertices.m_Size;                                         \
        HealthBarVertex_t& _v = m_vecSolidVertices.m_Memory[_i];             \
        _v.m_vPos = Vector((p).x, (p).y, 0.0f);                              \
        _v.m_Color.SetColor((col).r(), (col).g(), (col).b(), (col).a());     \
        _v.m_vUV.x = 0.0f;                                                   \
        _v.m_vUV.y = 0.0f;                                                   \
    } while (0)

void CDACHealthBarBatch::AddLine(const Vector2D& vStart, const Vector2D& vEnd, const Color& color) {
    int i0 = m_vecLineVertices.m_Size;
    if (i0 == m_vecLineVertices.m_Memory.NumAllocated())
        m_vecLineVertices.m_Memory.Grow(1);
    ++m_vecLineVertices.m_Size;
    HealthBarVertex_t& v0 = m_vecLineVertices.m_Memory[i0];
    v0.m_vPos = Vector(vStart.x, vStart.y, 0.0f);
    v0.m_Color.SetColor(color.r(), color.g(), color.b(), color.a());
    v0.m_vUV.x = 0.0f;
    v0.m_vUV.y = 0.0f;

    int i1 = m_vecLineVertices.m_Size;
    if (i1 == m_vecLineVertices.m_Memory.NumAllocated())
        m_vecLineVertices.m_Memory.Grow(1);
    ++m_vecLineVertices.m_Size;
    HealthBarVertex_t& v1 = m_vecLineVertices.m_Memory[i1];
    v1.m_vPos = Vector(vEnd.x, vEnd.y, 0.0f);
    v1.m_Color.SetColor(color.r(), color.g(), color.b(), color.a());
    v1.m_vUV.x = 0.0f;
    v1.m_vUV.y = 0.0f;
}

void CDACHealthBarBatch::AddSolidQuad(const Vector2D& vPos, const Vector2D& vSize, const Color& color) {
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x, vPos.y, color);
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x + vSize.x, vPos.y, color);
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x + vSize.x, vPos.y + vSize.y, color);
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x, vPos.y, color);
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x + vSize.x, vPos.y + vSize.y, color);
    PUSH_SOLID_XY(m_vecSolidVertices, vPos.x, vPos.y + vSize.y, color);
}

void CDACHealthBarBatch::AddTexturedQuad(const Vector2D& vPos, const Vector2D& vSize, const HealthBarSprite_t* pSprite, const Color& color) {
    if (!pSprite) {
        AddSolidQuad(vPos, vSize, color);
        return;
    }

    PUSH_TEX_XY(m_vecTexturedVertices, vPos.x, vPos.y, pSprite->m_vUncroppedMin.x, pSprite->m_vUncroppedMin.y, color);
    {
        Vector2D p = {vPos.x + vSize.x, vPos.y};
        PUSH_TEX_XY(m_vecTexturedVertices, p.x, p.y, pSprite->m_vUncroppedMax.x, pSprite->m_vUncroppedMin.y, color);
    }
    {
        Vector2D p = {vPos.x + vSize.x, vPos.y + vSize.y};
        PUSH_TEX_XY(m_vecTexturedVertices, p.x, p.y, pSprite->m_vUncroppedMax.x, pSprite->m_vUncroppedMax.y, color);
    }
    PUSH_TEX_XY(m_vecTexturedVertices, vPos.x, vPos.y, pSprite->m_vUncroppedMin.x, pSprite->m_vUncroppedMin.y, color);
    {
        Vector2D p = {vPos.x + vSize.x, vPos.y + vSize.y};
        PUSH_TEX_XY(m_vecTexturedVertices, p.x, p.y, pSprite->m_vUncroppedMax.x, pSprite->m_vUncroppedMax.y, color);
    }
    {
        Vector2D p = {vPos.x, vPos.y + vSize.y};
        PUSH_TEX_XY(m_vecTexturedVertices, p.x, p.y, pSprite->m_vUncroppedMin.x, pSprite->m_vUncroppedMax.y, color);
    }
}

void CDACHealthBarBatch::AddBeveledRectOutline(const Vector2D& vPos, const Vector2D& vSize, const Color& color) {
    if (vSize.x <= 0.0f || vSize.y <= 0.0f)
        return;
    if (vSize.x < 4.0f || vSize.y < 4.0f) {
        AddLine(vPos, Vector2D{vPos.x + vSize.x, vPos.y}, color);
        {
            Vector2D d{0.0f, vSize.y};
            AddLine(vPos, Vector2D{vPos.x + d.x, vPos.y + d.y}, color);
        }
        AddLine(Vector2D{vPos.x + vSize.x, vPos.y + vSize.y}, Vector2D{vPos.x + vSize.x, vPos.y}, color);
        {
            Vector2D d{0.0f, vSize.y};
            AddLine(Vector2D{vPos.x + vSize.x, vPos.y + d.y}, Vector2D{vPos.x + d.x, vPos.y + d.y}, color);
        }
        return;
    }

    Vector2D vTL = {vPos.x, vPos.y};
    Vector2D vBR = {vPos.x + vSize.x, vPos.y + vSize.y};

    // 4 beveled corners
    AddLine(Vector2D{vTL.x + 2.0f, vTL.y}, Vector2D{vTL.x, vTL.y + 2.0f}, color);
    AddLine(Vector2D{vBR.x - 3.0f, vTL.y}, Vector2D{vBR.x, vTL.y + 3.0f}, color);
    AddLine(Vector2D{vTL.x, vBR.y - 3.0f}, Vector2D{vTL.x + 3.0f, vBR.y}, color);
    AddLine(Vector2D{vBR.x - 4.0f, vBR.y}, Vector2D{vBR.x, vBR.y - 4.0f}, color);

    // 4 edges
    AddLine(Vector2D{vPos.x + 2.0f, vPos.y}, Vector2D{vBR.x - 3.0f, vTL.y}, color);
    AddLine(Vector2D{vPos.x, vPos.y + 2.0f}, Vector2D{vTL.x, vBR.y - 3.0f}, color);
    AddLine(Vector2D{vTL.x + 2.0f, vBR.y}, Vector2D{vBR.x - 3.5f, vBR.y}, color);
    AddLine(Vector2D{vBR.x, vTL.y + 2.0f}, Vector2D{vBR.x, vBR.y - 3.5f}, color);
}

void CDACHealthBarBatch::AddDropShadow(const Vector2D& vPos, const Vector2D& vSize, float flOpacity, float flShadowSize) {
    int nAlpha = (int)(flOpacity * 255.0f);
    if (nAlpha < 0)
        nAlpha = 0;
    else if (nAlpha > 255)
        nAlpha = 255;

    Color colSolid(0, 0, 0, nAlpha);
    Color colFade(0, 0, 0, 0);

    Vector2D vTR = {vPos.x + vSize.x, vPos.y};
    Vector2D vBR = {vTR.x, vPos.y + vSize.y};
    Vector2D vBL = {vPos.x, vBR.y};

    // Center quad
    PUSH_SHADOW_REF(vPos, colSolid);
    PUSH_SHADOW_REF(vTR, colSolid);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_REF(vPos, colSolid);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_REF(vBL, colSolid);

    // Top fade quad
    PUSH_SHADOW_VAL((Vector2D{vPos.x, vPos.y - flShadowSize}), colFade);
    PUSH_SHADOW_VAL((Vector2D{vTR.x, vTR.y - flShadowSize}), colFade);
    PUSH_SHADOW_REF(vTR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vPos.x, vPos.y - flShadowSize}), colFade);
    PUSH_SHADOW_REF(vTR, colSolid);
    PUSH_SHADOW_REF(vPos, colSolid);

    // Bottom fade quad
    PUSH_SHADOW_VAL((Vector2D{vBL.x, vBL.y + flShadowSize}), colFade);
    PUSH_SHADOW_VAL((Vector2D{vBR.x, vBR.y + flShadowSize}), colFade);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vBL.x, vBL.y + flShadowSize}), colFade);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_REF(vBL, colSolid);

    // Left fade quad
    PUSH_SHADOW_VAL((Vector2D{vPos.x - flShadowSize, vPos.y}), colFade);
    PUSH_SHADOW_REF(vPos, colSolid);
    PUSH_SHADOW_REF(vBL, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vPos.x - flShadowSize, vPos.y}), colFade);
    PUSH_SHADOW_REF(vBL, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vBL.x - flShadowSize, vBL.y}), colFade);

    // Right fade quad
    PUSH_SHADOW_VAL((Vector2D{vTR.x + flShadowSize, vTR.y}), colFade);
    PUSH_SHADOW_REF(vTR, colSolid);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vTR.x + flShadowSize, vTR.y}), colFade);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vBR.x + flShadowSize, vBR.y}), colFade);

    // 4 corner fade triangles
    PUSH_SHADOW_VAL((Vector2D{vPos.x, vPos.y - flShadowSize}), colFade);
    PUSH_SHADOW_REF(vPos, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vPos.x - flShadowSize, vPos.y}), colFade);

    PUSH_SHADOW_VAL((Vector2D{vTR.x, vTR.y - flShadowSize}), colFade);
    PUSH_SHADOW_REF(vTR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vTR.x + flShadowSize, vTR.y}), colFade);

    PUSH_SHADOW_VAL((Vector2D{vBL.x, vBL.y + flShadowSize}), colFade);
    PUSH_SHADOW_REF(vBL, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vBL.x - flShadowSize, vBL.y}), colFade);

    PUSH_SHADOW_VAL((Vector2D{vBR.x, vBR.y + flShadowSize}), colFade);
    PUSH_SHADOW_REF(vBR, colSolid);
    PUSH_SHADOW_VAL((Vector2D{vBR.x + flShadowSize, vBR.y}), colFade);
}
