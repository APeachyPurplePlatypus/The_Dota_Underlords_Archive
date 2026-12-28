// src: guess - world wind on trees render attribute setup (client.dll:0x75e120, 338 B)

#include "source2/interfaces/iworldrenderermgr.h"
#include "source2/scene_layer.h"
#include "source2/tier1/convar.h"

void ApplySceneLayerPostSetup(CSceneLayer* pLayer, void* pExtra) {
    if (!g_pWorldRendererMgr->IsWorldRendererAvailable()) {
        return;
    }
    if (!r_dota_allow_wind_on_trees.GetBool()) {
        return;
    }
    Vector v0, v1, v2;
    g_pWorldRendererMgr->DrawWorldDebugOverlay(pExtra, &v0, &v1, &v2);
    float flMinStrength = r_dota_wind_min_high_freq_strength.GetFloat() * 0.01f;
    float flStrength = (flMinStrength > v0.x) ? flMinStrength : v0.x;
    pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0xeb0d997eu, Vector4D(v0.x, v0.y, v0.z, flStrength));
    pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0xcde54581u, Vector4D(v1.x, v1.y, v1.z, 0.0f));
    pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0x0bb9ee08u, Vector4D(v2.x, v2.y, v2.z, 0.0f));
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0x27cd3e77u, 1);
}
