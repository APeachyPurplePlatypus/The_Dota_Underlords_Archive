// src: RTTI CStylePropertyBackgroundImage@panorama, client.dll 0xb42ce0
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_bgimage.h"

namespace panorama {

CStylePropertyBackgroundImage::~CStylePropertyBackgroundImage() {
    for (int i = 0; i < m_vecLayers.Count(); ++i)
        delete m_vecLayers[i];
}

} // namespace panorama
