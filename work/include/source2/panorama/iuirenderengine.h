#pragma once
// Canonical panorama::IUIRenderEngine interface (CPanel2D::AccessRenderingEngine / IUIPanel::UIRenderEngine).
// src: client.dll:0xb5b8f2 (CMoviePanel::Paint), 0xb612a2 (CRenderPanel::Paint), 0xb849f8..0xb84b81 (CTexturePanel::Paint).
#include <stdint.h>

#include "../color.h"

namespace panorama {

class IUIRenderEngine {
public:
    // slot 0 (+0x00) client.dll:0xb849f8 (CTexturePanel::Paint); guess: method and parameter names
    virtual void DrawSolidRect(float flLeft, float flTop, float flRight, float flBottom, Color color, bool bAntiAlias) = 0;
    virtual void DrawSolidRectEx() = 0;       // slot 1 (+0x08) uncalled render primitive; guess: name
    // slot 2 (+0x10) client.dll:0xb5b8f2 (CMoviePanel::Paint); guess: method and parameter names
    virtual void DrawTexturedRect(void* pTexture, uint32_t unFlags, float flLeft, float flTop, float flRight, float flBottom,
                                  float flU0, float flV0, float flU1, float flV1) = 0;
    // slots 3..8, 10..11 (+0x18..+0x40, +0x50..+0x58) uncalled render primitives; guess: names
    virtual void DrawTexturedRectEx() = 0;    // slot 3 (+0x18)
    virtual void DrawColoredRect() = 0;       // slot 4 (+0x20)
    virtual void DrawGradientRect() = 0;      // slot 5 (+0x28)
    virtual void DrawBorder() = 0;            // slot 6 (+0x30)
    virtual void DrawBoxShadow() = 0;         // slot 7 (+0x38)
    virtual void DrawTextLayout() = 0;        // slot 8 (+0x40)
    // slot 9 (+0x48) client.dll:0xb84a6d, 0xb84b81 (CTexturePanel::Paint); guess: method and parameter names
    virtual void DrawTexturedRectByID(void* pTexture, uint32_t unFlags, int nTextureID,
                                      float flLeft, float flTop, float flRight, float flBottom,
                                      float flU0, float flV0, float flU1, float flV1) = 0;
    virtual void PopClipRect() = 0;           // slot 10 (+0x50)
    virtual void FlushDrawCommands() = 0;     // slot 11 (+0x58)
    // slot 12 (+0x60) client.dll:0xb612a2 (CRenderPanel::Paint); guess: method and parameter names
    virtual void DrawRenderTexture(void* pRenderTexture, float flLeft, float flTop, float flRight, float flBottom,
                                   float flPadLeft, float flPadRight, float flPadTop, float flPadBottom,
                                   uint8_t unFlags) = 0;
};

} // namespace panorama
