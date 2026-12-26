// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
// panorama::CStylePropertyOpacityMask::BEquals (client.dll:0xb434e0, 163 B)
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_opacitymask.h"

namespace panorama {

bool FUN_bf6610(const CStyleImageString* pA, const CStyleImageString* pB); // src: client.dll:0xbf6610

class CStylePropertyOpacityMaskCompare : public CStylePropertyOpacityMask {
public:
    bool BEquals(const CStylePropertyOpacityMask* pOther) const;
};
static_assert(sizeof(CStylePropertyOpacityMaskCompare) == sizeof(CStylePropertyOpacityMask), "size");

bool CStylePropertyOpacityMaskCompare::BEquals(const CStylePropertyOpacityMask* pOther) const {
    if (m_eSym.m_nId != pOther->m_eSym.m_nId)
        return false;
    if (!FUN_bf6610(&m_strUrl, &pOther->m_strUrl) || m_flOpacity != pOther->m_flOpacity)
        return false;
    if (!FUN_bf6610(&m_strUrlSub1, &pOther->m_strUrlSub1) || m_flOpacitySub1 != pOther->m_flOpacitySub1)
        return false;
    if (!FUN_bf6610(&m_strUrlSub2, &pOther->m_strUrlSub2) || m_flOpacitySub2 != pOther->m_flOpacitySub2)
        return false;
    if (!FUN_bf6610(&m_strUrlSub3, &pOther->m_strUrlSub3) || m_flOpacitySub3 != pOther->m_flOpacitySub3)
        return false;
    return true;
}
}
