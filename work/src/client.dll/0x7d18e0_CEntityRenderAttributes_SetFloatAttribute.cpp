// src: client.dll:0x7d18e0 (called from C_BaseModelEntity::OnRenderAttributesChanged 0x602020
//      and Panorama render attribute helpers); layout in work/include/source2/client_render_attributes.h.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_render_attributes.h"

static inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) {
    return b.m_nHashCode == a.m_nHashCode;
}

// client.dll:0x7d18e0 (510 B)
// src: guess - CEntityRenderAttributes::SetFloatAttribute
void CEntityRenderAttributes::SetFloatAttribute(CUtlStringToken nName, float flValue) {
    RenderFloatAttribute_t entry;
    entry.m_nName = nName;
    entry.m_flValue = flValue;
    entry.m_bOverride = false;
    m_vecFloatAttrs.AddToTail(entry);
    if (m_vecDirtyFloatNames.Find(nName) == m_vecDirtyFloatNames.InvalidIndex()) {
        m_vecDirtyFloatNames.AddToTail(nName);
    }
    m_bDirty = true;
}
