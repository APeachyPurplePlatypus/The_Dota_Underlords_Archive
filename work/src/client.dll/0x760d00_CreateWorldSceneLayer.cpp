// src: guess - world scene layer creation and render attribute setup (client.dll:0x760d00, 848 B)

#include <stdio.h>

#include "source2/interfaces/iscenesystem.h"
#include "source2/scene_layer.h"
#include "source2/tier1/convar.h"

CSceneLayer* CreateWorldSceneLayer(const char* pszName, const SceneLayerSetupParams_t* pParams, int64_t hTarget, void* pUserData) {
    uint32_t nLayerType = pParams->m_bUseAltLayerType ? g_nSceneLayerTypeAlt : g_nSceneLayerTypeDefault;
    CSceneLayer* pLayer = pParams->m_pView->AddLayer(pszName, pParams->m_Desc, &nLayerType, nullptr);
    pLayer->m_bHasTarget = (hTarget != -1);
    pLayer->m_pUserData = pUserData;
    pLayer->m_hTarget = hTarget;
    pLayer->m_bEnableFlag = true;
    pLayer->m_nObjectFlags460 |= 2;
    pLayer->m_nObjectFlags468 |= 0x40000000000ULL;
    if (pParams->m_nToken != 0) {
        pLayer->m_nLayerToken = pParams->m_nToken;
    }
    pLayer->m_nLayerFlags |= 0x2001;
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0x38156425u, pParams->m_bFlag4C);
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0xd29028f2u, pParams->m_bFlag4E);
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0xec2db749u, pParams->m_bFlag4F);
    if (pParams->m_hTarget40 != -1) {
        pLayer->SetRenderTarget(0x4fc05b3au, pParams->m_hTarget40);
        pLayer->m_bHasDepthTarget = true;
    }
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0x27452deau, pParams->m_bFlag51);
    if (pParams->m_bFlag51) {
        Vector vecColor{ 1.0f, 1.0f, 1.0f };
        sscanf(r_dac_particle_desat_color.GetString(), "%f %f %f", &vecColor.x, &vecColor.y, &vecColor.z);
        pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0xbb3e9039u, Vector4D(vecColor.x, vecColor.y, vecColor.z, 0.0f));
        float flStrength = r_dac_particle_desat_amount.GetFloat();
        pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0x2238ea95u, Vector4D(flStrength, flStrength, flStrength, flStrength));
    }
    if (pParams->m_hTarget30 != -1) {
        pLayer->m_RenderAttributes.m_IntAttrs.Set(0x1616cc31u, 1);
        pLayer->SetRenderTarget(0x959c7184u, pParams->m_hTarget30);
    }
    if (pParams->m_hTarget38 != -1) {
        pLayer->m_RenderAttributes.m_IntAttrs.Set(0x6479bfcdu, 1);
        pLayer->SetRenderTarget(0x7281e6edu, pParams->m_hTarget38);
    }
    pLayer->m_RenderAttributes.SetTexture(0x6543d082u, g_pSceneSystem->GetDefaultSceneResource(0));
    if (pParams->m_bFlag4D) {
        pLayer->m_RenderAttributes.m_Vec4Attrs.Set(0x3b9c8ee1u, Vector4D(1.0f, 1.0f, 1.0f, 1.0f));
    }
    pLayer->LayerSlot08(pLayer);
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0xe51867ddu, 1);
    pLayer->m_RenderAttributes.m_IntAttrs.Set(0x2467e787u, 1);
    ApplySceneLayerPostSetup(pLayer, pParams->m_pExtra08);
    return pLayer;
}
