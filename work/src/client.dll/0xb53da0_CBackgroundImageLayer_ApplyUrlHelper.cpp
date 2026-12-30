// src: guess - client.dll:0xb53da0 loads background-image URLs for a panel.
#include "source2/panorama/movie_player.h"
#include "source2/panorama_style_bgimage.h"

namespace panorama {

void CBackgroundImageLayer::ApplyUrlHelper(IUIPanel* panel) const {
    if (!panel || !m_strUrl.m_pString || !*m_strUrl.m_pString)
        return;

    CMediaSource media(m_strUrl.Get());
    enum : unsigned { Image = 1, WebM = 2 };
    const unsigned type = media.ClassifyMediaExtension();
    if (type > Image) {
        if (type != WebM)
            return;

        auto* player = new CPanoramaVideoPlayer(panel->GetVideoRenderer());
        m_pVideoPlayer = player;
        player->Release();
        if (!m_pVideoPlayer->Load(m_strUrl.Get()))
            m_pVideoPlayer = nullptr;
        else
            m_pVideoPlayer->SetRepeat(true);
        return;
    }

    const char* extension = V_GetFileExtension(m_strUrl.Get());
    const bool isSvg = extension && (!_V_strnicmp_fast(extension, "vsvg", 4) || !_V_strnicmp_fast(extension, "svg", 3));
    if (isSvg) {
        DevWarning("WARNING: %s used as background-image. Won't be resized on resolution change, "
                   "full svg support for background-images not yet implemented.\n", m_strUrl.Get());
    }

    constexpr int backgroundImageFormat = 2;
    IImageSourceRef* image = panel->UIImageManager()->LoadImageFromURL(
        panel, nullptr, m_strUrl.Get(), false, backgroundImageFormat);
    if (m_pImage)
        m_pImage->Release();
    m_pImage = image;
}

} // namespace panorama
