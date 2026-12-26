// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CStylePropertyBackgroundImage@panorama, FUN_b42bc0
struct CStyleBackgroundLayer { };
struct Vector2D { float x, y; };
void ScaleLayer(CStyleBackgroundLayer* pLayer, float x, float y);
class CStylePropertyBackgroundImage {
public:
    char unk0[0x10];
    int m_nLayers;
    CStyleBackgroundLayer** m_pLayers;
    void ScaleAll(const Vector2D* pScale);
};
static_assert(__builtin_offsetof(CStylePropertyBackgroundImage, m_nLayers) == 0x10, "layout");
static_assert(__builtin_offsetof(CStylePropertyBackgroundImage, m_pLayers) == 0x18, "layout");
void CStylePropertyBackgroundImage::ScaleAll(const Vector2D* pScale)
{
    for (int i = 0; i < m_nLayers; i++)
        ScaleLayer(m_pLayers[i], pScale->x, pScale->y);
}
