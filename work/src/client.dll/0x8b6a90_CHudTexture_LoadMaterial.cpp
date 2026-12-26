// src: public Source SDK game/client/hud.cpp (CHud::SetupNewHudTexture holds this calculation of the coordinates).
#include "source2/client_hud_texture.h"
#include "source2/interfaces/imaterial2.h"
#include "source2/interfaces/irenderdevice.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tier1/resourcename.h"

// guess: name. A material by its name, null when the name has another type or the resource is unknown.
static inline ResourceHandle_t FindMaterialResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_MATERIAL) && pResourceSystem->GetResourceState(name)) {
        return pResourceSystem->FindOrRegisterResourceByName(name, false);
    }
    return nullptr;
}

// client.dll:0x8b6a90 (552 B)
bool CHudTexture::LoadMaterial() {
    if (texCoords[0] != 0.0f || texCoords[1] != 0.0f || texCoords[2] != 0.0f || texCoords[3] != 0.0f) {
        return true;
    }
    if (!hMaterial) {
        CResourceName name(szTextureFile);
        hMaterial = FindMaterialResource(g_pResourceSystem, name);
    }
    if (!hMaterial || !static_cast<IMaterial2*>(hMaterial->m_pData)->IsLoaded()) {
        return false;
    }
    IMaterial2* pMaterial = hMaterial ? static_cast<IMaterial2*>(hMaterial->m_pData) : nullptr;
    HRenderTexture hTexture = pMaterial->GetRepresentativeTexture();
    if (!hTexture.m_pBinding || !hTexture.m_pBinding->m_pData) {
        return false;
    }
    const CTextureDesc* pDesc = g_pRenderDevice->GetTextureDesc(hTexture);
    int wide = pDesc->m_nWidth;
    int tall = pDesc->m_nHeight;
    texCoords[0] = (float)(rc.left + 0.5f) / (float)wide;
    texCoords[1] = (float)(rc.top + 0.5f) / (float)tall;
    texCoords[2] = (float)(rc.right - 0.5f) / (float)wide;
    texCoords[3] = (float)(rc.bottom - 0.5f) / (float)tall;
    return true;
}
