// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CStylePropertyBackgroundImage@panorama, FUN_b42c30
struct CPanelStyle;
struct CStyleBackgroundLayer { };
void ApplyLayer(CStyleBackgroundLayer* pLayer, CPanelStyle* pStyle);
class CStylePropertyBackgroundImage {
public:
    char unk0[0x10];
    int m_nLayers;
    CStyleBackgroundLayer** m_pLayers;
    void ApplyAll(CPanelStyle* pStyle);
};
static_assert(__builtin_offsetof(CStylePropertyBackgroundImage, m_nLayers) == 0x10, "layout");
static_assert(__builtin_offsetof(CStylePropertyBackgroundImage, m_pLayers) == 0x18, "layout");
void CStylePropertyBackgroundImage::ApplyAll(CPanelStyle* pStyle)
{
    for (int i = 0; i < m_nLayers; i++)
        ApplyLayer(m_pLayers[i], pStyle);
}
