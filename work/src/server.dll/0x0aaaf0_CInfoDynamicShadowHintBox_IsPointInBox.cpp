// src: RTTI (.?AVCInfoDynamicShadowHintBox@@ slot 210, server.dll:0x0aaaf0, 253 B);
//      schema (CInfoDynamicShadowHintBox::m_vBoxMins +0x458, m_vBoxMaxs +0x464);
//      public Source 2 SDK WorldToEntitySpace (source2/server_entity_space.h) & AABB_t (source2/navlib_volumes.h).
#include "source2/server_info_dynamic_shadow_hint.h"
#include "source2/server_entity_space.h"
#include "source2/navlib_volumes.h"

// src: public Source 2 SDK mathlib/aabb.h AABB_t::Contains(const Vector&)
static inline bool AABB_Contains(const AABB_t& box, const Vector& pt) {
    return pt.x >= box.m_vMinBounds.x && pt.y >= box.m_vMinBounds.y && pt.z >= box.m_vMinBounds.z &&
           pt.x <= box.m_vMaxBounds.x && pt.y <= box.m_vMaxBounds.y && pt.z <= box.m_vMaxBounds.z;
}

// src: guess - tests whether a world-space point lies inside the hint box's local AABB
bool CInfoDynamicShadowHintBox::IsPointInBox(const Vector& vPos) const {
    Vector vLocal;
    WorldToEntitySpace(this, vPos, &vLocal);
    AABB_t box;
    box.m_vMinBounds = m_vBoxMins;
    box.m_vMaxBounds = m_vBoxMaxs;
    return AABB_Contains(box, vLocal);
}
