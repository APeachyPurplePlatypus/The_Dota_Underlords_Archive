// src: guess - clamp image/panel pan delta along Y and X axes (client.dll:0xba9620, 482 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stddef.h>
#include <stdint.h>

namespace panorama {

struct IUIPanel {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318();
    virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358();
    virtual void v360();
    virtual float GetScaleY();  // +0x368
    virtual float GetScaleX();  // +0x370
};

struct CPanel2D {
    void* m_pVTable;     // +0x00
    IUIPanel* m_pPanel;  // +0x08
};

class CPannableImage {
public:
    void ClampPanDelta(float* pDeltaY, float* pDeltaX);

    uint64_t m_Reserved00[5];   // +0x00..+0x28
    float m_flOffsetX;          // +0x28
    float m_flOffsetY;          // +0x2c
    uint32_t m_Reserved30;      // +0x30
    float m_flScale;            // +0x34
    uint64_t m_Reserved38;      // +0x38
    CPanel2D* m_pPanel;         // +0x40
    uint32_t m_Reserved48;      // +0x48
    float m_flPadWidth;         // +0x4c
    float m_flPadHeight;        // +0x50
    float m_flContentWidth;     // +0x54
    float m_flContentHeight;    // +0x58
    uint8_t m_Reserved5C[0x22]; // +0x5c..+0x7e
    bool m_bClampToPad;         // +0x7e
};
static_assert(offsetof(CPannableImage, m_flOffsetX) == 0x28, "m_flOffsetX");
static_assert(offsetof(CPannableImage, m_flOffsetY) == 0x2c, "m_flOffsetY");
static_assert(offsetof(CPannableImage, m_flScale) == 0x34, "m_flScale");
static_assert(offsetof(CPannableImage, m_pPanel) == 0x40, "m_pPanel");
static_assert(offsetof(CPannableImage, m_flPadWidth) == 0x4c, "m_flPadWidth");
static_assert(offsetof(CPannableImage, m_flPadHeight) == 0x50, "m_flPadHeight");
static_assert(offsetof(CPannableImage, m_flContentWidth) == 0x54, "m_flContentWidth");
static_assert(offsetof(CPannableImage, m_flContentHeight) == 0x58, "m_flContentHeight");
static_assert(offsetof(CPannableImage, m_bClampToPad) == 0x7e, "m_bClampToPad");

static float ClampFloat(float flVal, float flMin, float flMax) {
    if (flVal < flMin) {
        return flMin;
    }
    return flVal < flMax ? flVal : flMax;
}

void CPannableImage::ClampPanDelta(float* pDeltaY, float* pDeltaX) {
    float flTotalWidth = m_flContentWidth + m_flPadWidth;
    float flTotalHeight = m_flContentHeight + m_flPadHeight;

    if (flTotalWidth != 0.0f && m_flContentWidth != 0.0f) {
        float flAspect = m_flContentHeight / m_flContentWidth;
        if (flTotalHeight / flTotalWidth > flAspect) {
            flTotalWidth = flTotalHeight / flAspect;
        } else {
            flTotalHeight = flAspect * flTotalWidth;
        }
    }

    float flScaleY = m_pPanel->m_pPanel->GetScaleY();
    float flMaxOffsetY = ((flTotalHeight * m_flScale - m_flContentHeight) * 0.5f) / flScaleY;
    if (m_bClampToPad) {
        float flScaleY2 = m_pPanel->m_pPanel->GetScaleY();
        flMaxOffsetY = ((m_flScale * m_flPadHeight - m_flContentHeight) * 0.5f) / flScaleY2;
    }

    float flMaxDeltaY = flMaxOffsetY - m_flOffsetY;
    float flNegMinDeltaY = m_flOffsetY + flMaxOffsetY;

    float flScaleX = m_pPanel->m_pPanel->GetScaleX();
    float flMaxOffsetX = ((m_flScale * flTotalWidth - m_flContentWidth) * 0.5f) / flScaleX;
    if (m_bClampToPad) {
        float flScaleX2 = m_pPanel->m_pPanel->GetScaleX();
        flMaxOffsetX = ((m_flScale * m_flPadWidth - m_flContentWidth) * 0.5f) / flScaleX2;
    }

    float flMaxDeltaX = flMaxOffsetX - m_flOffsetX;
    float flNegMinDeltaX = m_flOffsetX + flMaxOffsetX;

    if (m_flScale * flTotalHeight > m_flContentHeight) {
        *pDeltaY = ClampFloat(*pDeltaY, -flNegMinDeltaY, flMaxDeltaY);
    } else {
        *pDeltaY = 0.0f;
        m_flOffsetY = 0.0f;
    }

    if (flTotalWidth * m_flScale > m_flContentWidth) {
        *pDeltaX = ClampFloat(*pDeltaX, -flNegMinDeltaX, flMaxDeltaX);
    } else {
        *pDeltaX = 0.0f;
        m_flOffsetX = 0.0f;
    }
}

} // namespace panorama
