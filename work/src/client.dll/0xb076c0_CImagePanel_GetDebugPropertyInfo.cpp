// src: RTTI .?AVCImagePanel@panorama@@ (vtable client.dll:0xcc00d8 slot 69 -> 0xb076c0);
//      str "srcset_current", "src", "defaultsrc", "scaling", "none".
//      Matched via local MSVC permuter / near-miss registry.
// Area panorama: 14.29.30148 --profile valve /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/debug_property_output.h"

namespace panorama {

struct ImageScalingName_t {
    int32_t m_eScaling;
    const char* m_pchName;
};
extern const ImageScalingName_t g_ImageScalingNames[8]; // src: client.dll:0xcbff90 ("none", "stretch", "stretchx" ...)

// guess: name.
inline const char* ImageScalingName(int32_t eScaling) {
    for (uint32_t i = 0; i < 8; i++) {
        if (g_ImageScalingNames[i].m_eScaling == eScaling)
            return g_ImageScalingNames[i].m_pchName;
    }
    return "Unknown";
}

// client.dll:0xb076c0 (886 B, 5 chunks)
void CImagePanel::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) {
    CPanel2D::GetDebugPropertyInfo(pvecProperties);

    DebugPropertyOutput_t* pProperty = new DebugPropertyOutput_t();
    pProperty->m_strName = m_pSourceSet ? "srcset_current" : "src";
    pProperty->m_strValue = m_pImageSource && m_pImageSource->IsValid() ? m_strDefaultImage.Get() : "none";
    pvecProperties->AddToTail(pProperty);

    pProperty = new DebugPropertyOutput_t();
    pProperty->m_strName = "defaultsrc";
    pProperty->m_strValue = m_pImageSource && m_pImageSource->IsValid() ? m_strFallbackImage.Get() : "none";
    pvecProperties->AddToTail(pProperty);

    pProperty = new DebugPropertyOutput_t();
    pProperty->m_strName = "scaling";
    pProperty->m_strValue = ImageScalingName(m_nScalingMode);
    pvecProperties->AddToTail(pProperty);
}

} // namespace panorama
