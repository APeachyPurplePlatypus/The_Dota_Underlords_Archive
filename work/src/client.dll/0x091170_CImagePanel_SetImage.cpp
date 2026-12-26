// src: RTTI (.?AVCImagePanel@panorama@@), str "CImagePanel::SetImage" (client.dll:0x091170)
// panorama::CImagePanel::SetImage wrapper building ImageSourceDesc_t on the stack and calling SetImageInternal (0xb09070).
#include "source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0x091170
void CImagePanel::SetImage(const char* pchSource, const char* pchDefault, const char* pchUnk, int32_t nWidth,
                           int32_t nHeight, float flScale, const ImageCropRect_t* pCropRect) {
    ImageSourceDesc_t desc;
    if (pCropRect) {
        desc.m_CropRect = *pCropRect;
    }
    desc.m_nSubRectX = nWidth;
    desc.m_nSubRectY = nHeight;
    desc.m_flScale = flScale;
    desc.m_bHasCropRect = m_bPreserveAspect;
    SetImageInternal(pchSource, pchDefault, pchUnk, desc);
}

} // namespace panorama
