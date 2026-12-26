// src: guess - scrollbar/slider pointer coordinate to value mapping (client.dll:0xb73c40, 217 B)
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
    virtual float GetActualLayoutWidth();   // +0x320
    virtual float GetActualLayoutHeight();  // +0x328
    virtual float GetDesiredLayoutWidth();  // +0x330
    virtual float GetDesiredLayoutHeight(); // +0x338
    virtual float GetActualXOffset();       // +0x340
    virtual float GetActualYOffset();       // +0x348
};

struct CPanel2D {
    void* m_pVTable;     // +0x00
    IUIPanel* m_pPanel;  // +0x08
};

class CSlider {
public:
    float GetValueFromPosition(float flX, float flY) const;

    void* m_pVTable;           // +0x00
    uint64_t m_Reserved08[3];  // +0x08..+0x20
    CPanel2D* m_pThumb;        // +0x20
    CPanel2D* m_pTrack;        // +0x28
    uint64_t m_Reserved30[2];  // +0x30..+0x40
    float m_flMin;             // +0x40
    float m_flMax;             // +0x44
    uint32_t m_Reserved48[6];  // +0x48..+0x60
    int32_t m_nOrientation;    // +0x60
};
static_assert(offsetof(CSlider, m_pThumb) == 0x20, "CSlider::m_pThumb");
static_assert(offsetof(CSlider, m_pTrack) == 0x28, "CSlider::m_pTrack");
static_assert(offsetof(CSlider, m_flMin) == 0x40, "CSlider::m_flMin");
static_assert(offsetof(CSlider, m_flMax) == 0x44, "CSlider::m_flMax");
static_assert(offsetof(CSlider, m_nOrientation) == 0x60, "CSlider::m_nOrientation");

float CSlider::GetValueFromPosition(float flX, float flY) const {
    float flFraction;
    if (m_nOrientation == 0) {
        float flRelY = flY - m_pTrack->m_pPanel->GetActualYOffset();
        float flTrackH = m_pTrack->m_pPanel->GetActualLayoutHeight();
        float flThumbH = m_pThumb->m_pPanel->GetDesiredLayoutHeight();
        flFraction = 1.0f - flRelY / (flTrackH - flThumbH);
    } else {
        float flRelX = flX - m_pTrack->m_pPanel->GetActualXOffset();
        float flTrackW = m_pTrack->m_pPanel->GetActualLayoutWidth();
        float flThumbW = m_pThumb->m_pPanel->GetDesiredLayoutWidth();
        flFraction = flRelX / (flTrackW - flThumbW);
    }
    return (m_flMax - m_flMin) * flFraction + m_flMin;
}

} // namespace panorama
