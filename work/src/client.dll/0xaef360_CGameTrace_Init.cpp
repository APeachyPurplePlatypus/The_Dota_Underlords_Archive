// src: client.dll:0xaef383 calls the out-of-line operator new.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_gamemovement.h"
#include "source2/hitbox.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/mathlib/matrix3x4.h"
#include "source2/physics_surface_properties.h"
#include "source2/tier1/strtools.h"

CHitBox::CHitBox()
    : m_nBoneNameHash(0), m_nGroupId(0), m_cRenderColor(255, 255, 255, 255), m_nHitBoxIndex(0),
      m_vMinBounds(vec3_origin), m_vMaxBounds(vec3_origin), m_flShapeRadius(0.0f) {
    SetIdentityMatrix(m_mTransform);
    _V_strncpy(m_szName, "invalid_hitbox", sizeof(m_szName));
    _V_strncpy(m_szBoneName, "invalid_bone", sizeof(m_szBoneName));
    _V_strncpy(m_szSurfaceProperty, "default", sizeof(m_szSurfaceProperty));

    m_name.Set(m_szName);
    m_sSurfaceProperty.Set(m_szSurfaceProperty);
    m_nGroupId = 0;
    m_sBoneName.Set(m_szBoneName);
    m_nBoneNameHash = MakeStringToken(m_szBoneName).m_nHashCode;

    m_cRenderColor.r = 0;
    m_cRenderColor.g = 0;
    m_cRenderColor.b = 0;
    m_cRenderColor.a = 0;
    m_nHitBoxIndex = 0;
    m_vMinBounds.Init();
    m_vMaxBounds.Init();
}

// src: guess - reset the trace to a miss, client.dll:0xaef360
void CGameTrace::Init() {
    static CHitBox* s_pInvalidHitbox;
    if (!s_pInvalidHitbox)
        s_pInvalidHitbox = new CHitBox;

    m_pSurfaceProperties = g_pDefaultSurfaceProperties;
    m_nTriangle = -1;
    m_flFraction = 1.0f;
    m_bStartInSolid = false;
    m_nContents = 0;
    m_vHitNormal.Init();
    m_flHitOffset = 0.0f;
    m_pEnt = nullptr;
    m_pHitbox = s_pInvalidHitbox;
    m_hBody = nullptr;
    m_hShape = nullptr;
    m_nHitboxBoneIndex = -1;
    m_eRayType = 0;
    m_bExactHitPoint = false;
}
