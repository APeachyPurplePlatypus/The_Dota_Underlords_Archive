// src: client.dll:0x7d1ae0 (sibling of CEntityRenderAttributes::SetFloatAttribute 0x7d18e0);
//      layout in work/include/source2/client_render_attributes.h.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_render_attributes.h"

static inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) {
    return b.m_nHashCode == a.m_nHashCode;
}

// client.dll:0x7d1ae0 (577 B, chained 3 chunks)
// src: guess - CEntityRenderAttributes::SetVector4DAttribute
void CEntityRenderAttributes::SetVector4DAttribute(CUtlStringToken nName, const Vector4D& value) {
    RenderVector4DAttribute_t entry;
    entry.m_nName = nName;
    entry.m_vecValue = value;
    entry.m_bOverride = false;
    m_vecVec4Attrs.AddToTail(entry);
    if (m_vecDirtyVec4Names.Find(nName) == m_vecDirtyVec4Names.InvalidIndex()) {
        m_vecDirtyVec4Names.AddToTail(nName);
    }
    m_bDirty = true;
}
