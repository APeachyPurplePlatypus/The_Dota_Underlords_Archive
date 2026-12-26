// Link-time (/GL) group: C_EnvSky::SetSky with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument
// the link drops.
// src: schema C_EnvSky (members in their order); caller client.dll:0x5d11ad passes the sky members of another entity
#include "source2/client_env_sky.h"
#include "source2/client_render_callbacks.h"
#include "source2/resource_strong_handle.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

typedef CStrongHandle<InfoForResourceTypeIMaterial2> HMaterialStrong;

// The handle takes a reference of its own; nothing happens when it names the resource already. guess: name
static inline void AssignStrongHandle(HMaterialStrong& hMaterial, const HMaterialStrong& hOther) {
    if (hMaterial.m_pBinding == hOther.m_pBinding)
        return;
    hMaterial.Release();
    hMaterial.m_pBinding = hOther.m_pBinding;
    if (hMaterial.m_pBinding) {
        if (hMaterial.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(hMaterial.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&hMaterial));
        ++hMaterial.m_pBinding->m_nRefCount;
    }
}

static inline void SetNetworkColor(CNetworkColor32& color, Color newColor) { // guess: name; the four bytes in one step
    int32_t& nCurrent = *reinterpret_cast<int32_t*>(&color.m_Value);
    int32_t nNew = *reinterpret_cast<const int32_t*>(&newColor);
    if (nCurrent != nNew)
        nCurrent = nNew;
}

// client.dll:0x276fe0 (612 B)
void C_EnvSky::SetSky(const CWeakHandle<InfoForResourceTypeIMaterial2>& hSkyMaterial, const QAngle& angSky, Color tintColor,
                      int nFogType, float flFogMinStart, float flFogMinEnd, float flFogMaxStart, float flFogMaxEnd) {
    HMaterialStrong& hCurrent = *reinterpret_cast<HMaterialStrong*>(&m_hSkyMaterial);
    AssignStrongHandle(hCurrent, HMaterialStrong(hSkyMaterial));
    m_angSky = angSky;
    m_bSkyObjectCreated = true;
    m_nFogType = nFogType;
    SetNetworkColor(m_vTintColor, tintColor);
    m_flFogMinStart = flFogMinStart;
    m_flFogMinEnd = flFogMinEnd;
    m_flFogMaxStart = flFogMaxStart;
    m_flFogMaxEnd = flFogMaxEnd;
    if (m_pRenderComponent)
        MarkRenderCallbacksChanged(m_pRenderComponent);
}
