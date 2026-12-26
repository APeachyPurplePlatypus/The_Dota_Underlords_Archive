// src: RTTI CDAC_UI_Banner_Paintin, slot 25, client.dll:0x115010
#include "source2/client_ui_banner_paintin.h"
#include "source2/panorama/parsed_panel_property.h"

namespace panorama {

bool BParseStyleFloat(float*, const char*, const char**); // src: client.dll:0xb3a290

// src: guess - client.dll:0xb09146 copies these fields to CImagePanel +0x40..+0x8c.
struct ImageLoadOptions_t {
    CUtlString m_strSource;
    int m_nTexWidth;
    int m_nTexHeight;
    int m_nSubRectX;
    int m_nSubRectY;
    float m_flScale;
    ImageCropRect_t m_CropRect;
    bool m_bPreserveAspect;

    explicit ImageLoadOptions_t(const CImagePanel* panel) {
        m_nTexWidth = m_nTexHeight = -1;
        m_bPreserveAspect = panel->m_bPreserveAspect;
        // Only the trailing word of the crop rect is reset in this path.
        m_CropRect.m_flValues[11] = 0.0f;
        m_nSubRectX = m_nSubRectY = -1;
        m_flScale = -1.0f;
    }
};
static_assert(sizeof(ImageLoadOptions_t) == 0x50, "image options");

// src: guess - CImagePanel image loader, explicit receiver, client.dll:0xb09070.
void SetImage(CImagePanel*, const char*, const char*, bool, const ImageLoadOptions_t&);

// src: guess - use each strip's own image options for the two loads at 0x115314 and 0x115368.
inline void SetImage(CImagePanel* panel, const char* path) {
    ImageLoadOptions_t options(panel);
    SetImage(panel, path, nullptr, false, options);
}
}

bool CDAC_UI_Banner_Paintin::BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& properties)
{
    using namespace panorama;
    static CPanoramaSymbol headline("headline");
    static CPanoramaSymbol subhead("subhead");
    static CPanoramaSymbol framerate("framerate");
    static CPanoramaSymbol framecount("framecount");
    static CPanoramaSymbol animcount("animcount");
    static CPanoramaSymbol spritesheet("spritesheet");

    bool success = true;
    for (const auto& prop : properties) {
        if (prop.m_Name == headline) {
            m_pHeadlineLabel->SetText(prop.m_pchValue, 0);
            m_bHasSubhead = strlen(prop.m_pchValue) > 0;
        } else if (m_bHasSubhead && prop.m_Name == subhead) {
            m_pSubheadLabel->SetText(prop.m_pchValue, 0);
        } else if (prop.m_Name == framerate) {
            BParseStyleFloat(&m_flFrameRate, prop.m_pchValue, nullptr);
        } else if (prop.m_Name == framecount) {
            float frames;
            BParseStyleFloat(&frames, prop.m_pchValue, nullptr);
            m_nFrameCount = static_cast<int>(frames);
        } else if (prop.m_Name == animcount) {
            float animations;
            BParseStyleFloat(&animations, prop.m_pchValue, nullptr);
            m_nAnimCount = static_cast<int>(animations);
        } else if (m_bHasSubhead && prop.m_Name == spritesheet) {
            m_pszSpriteSheet = prop.m_pchValue;
            SetImage(m_pHeadlineAnim, m_pszSpriteSheet);
            SetImage(m_pSubheadAnim, m_pszSpriteSheet);
        }
    }
    if (!CPanel2D::BSetProperties(properties))
        success = false;
    return success;
}
