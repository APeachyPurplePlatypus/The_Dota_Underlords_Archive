// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
// panorama::CStylePropertyBackgroundImage::BEquals (client.dll:0xb42a40, 374 B)
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_bgimage.h"

namespace panorama {

bool FUN_bf6610(const CBackgroundImageUrl* pA, const CBackgroundImageUrl* pB); // src: client.dll:0xbf6610

class CStylePropertyBackgroundImageCompare : public CStylePropertyBackgroundImage {
public:
    bool BEquals(const CStylePropertyBackgroundImage* pOther) const;
};
static_assert(sizeof(CStylePropertyBackgroundImageCompare) == sizeof(CStylePropertyBackgroundImage), "size");

bool CStylePropertyBackgroundImageCompare::BEquals(const CStylePropertyBackgroundImage* pOther) const {
    if (m_eSym.m_nId != pOther->m_eSym.m_nId)
        return false;
    int i = 0;
    int j = 0;
    for (;;) {
        const CBackgroundImageLayer* a;
        if (i >= m_vecLayers.m_Size) {
            if (j >= pOther->m_vecLayers.m_Size)
                return true;
            a = nullptr;
        } else {
            a = m_vecLayers.m_Memory.m_pMemory[i];
            if (a && a->m_bPendingRemoval) {
                i++;
                continue;
            }
        }
        const CBackgroundImageLayer* b;
        if (j < pOther->m_vecLayers.m_Size) {
            b = pOther->m_vecLayers.m_Memory.m_pMemory[j];
            if (b && b->m_bPendingRemoval) {
                j++;
                continue;
            }
        } else {
            b = nullptr;
        }
        if (!a || !b)
            return false;
        if (a->m_nLoadState != b->m_nLoadState)
            return false;
        if (!FUN_bf6610(&a->m_strUrl, &b->m_strUrl))
            return false;
        if (a->m_Position.m_ePosXOrigin != b->m_Position.m_ePosXOrigin)
            return false;
        if (a->m_Position.m_PosX.m_flValue != b->m_Position.m_PosX.m_flValue)
            return false;
        if (a->m_Position.m_PosX.m_eUnits != b->m_Position.m_PosX.m_eUnits)
            return false;
        if (a->m_Position.m_ePosYOrigin != b->m_Position.m_ePosYOrigin)
            return false;
        if (a->m_Position.m_PosY.m_flValue != b->m_Position.m_PosY.m_flValue)
            return false;
        if (a->m_Position.m_PosY.m_eUnits != b->m_Position.m_PosY.m_eUnits)
            return false;
        if (a->m_Width.m_flValue != b->m_Width.m_flValue)
            return false;
        if (a->m_Width.m_eUnits != b->m_Width.m_eUnits)
            return false;
        if (a->m_Height.m_flValue != b->m_Height.m_flValue)
            return false;
        if (a->m_Height.m_eUnits != b->m_Height.m_eUnits)
            return false;
        if (a->m_Repeat.m_eX != b->m_Repeat.m_eX)
            return false;
        if (a->m_Repeat.m_eY != b->m_Repeat.m_eY)
            return false;
        if (a->m_bSizeCoverOrContain != b->m_bSizeCoverOrContain)
            return false;
        i++;
        j++;
    }
}
}
