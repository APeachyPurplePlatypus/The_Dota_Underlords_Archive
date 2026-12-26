// src: guess - CDACViewRender helper releasing two strong resource handles (cls=CDACViewRender)
// client.dll:0x6cf1d0 (222 B, build 552)

#include "source2/client_dac_view_render.h"

void CDACViewRender::ReleaseHandles() {
    m_hSunShadowDepthTexture.~CStrongHandle();
    m_hSunShadowColorTexture.~CStrongHandle();
}
