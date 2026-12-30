// src: RTTI (.?AVCRopeKeyframe@@, .?AVCRopeKeyframeAlias_move_rope@@ in server.dll, vtable slot 5);
//      str ("CRopeKeyframe::Precache:: path '%s' is a vmt! Fixing for now.\n",
//           "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
//           "materials/cable/rope_shadowdepth.vmat", "materials/cable/cable.vmat",
//           "materials/cable/rope.vmat", "materials/cable/chain.vmat", ".vmat", "%s.vmat", "vmt");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning, tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z,
//           tier0.dll!V_stricmp_fast, tier0.dll!_V_SetExtension).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_rope_keyframe.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

void Server_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: server.dll:0xb19690
bool VariantToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int32_t* pOut);                 // src: server.dll:0x22dc00
void Server_FormatToBuffer512(char* pDest, const char* pFormat, ...);                             // src: server.dll:0x3c6800
extern const CEntityKeyValues::KeyValueInfo_t g_EmptyKeyValue;                                    // src: server.dll:0x12be988

static inline void PrecacheMaterial(const char* pszPath, CEntityPrecacheContext* pContext) {
    IEntityResourceManifest* pManifest = pContext->m_pManifest;
    if (!pManifest) {
        pManifest = g_pRopeEntitySystem->m_pDefaultManifest;
    }
    if (!V_GetFileExtension(pszPath)) {
        Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", pszPath);
    }
    pManifest->AddParticleSystem(pszPath);
}

static inline const CEntityKeyValues::KeyValueInfo_t* FindKeyValue(const CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nCount = pKV->m_Keys.Count();
    int nFound = -1;
    for (int i = 0; i < nCount; ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            nFound = i;
            break;
        }
    }
    if (nFound >= 0) {
        return &pKV->m_Values[nFound];
    }
    return &g_EmptyKeyValue;
}

static inline int32_t GetKeyInt(const CEntityKeyValues* pKV, uint32_t nKeyHash, int32_t nDefault = 0) {
    const CEntityKeyValues::KeyValueInfo_t* pVal = FindKeyValue(pKV, nKeyHash);
    int32_t nOut = nDefault;
    VariantToInt(pVal, &nOut);
    return nOut;
}

// server.dll:0x932c70 (782 B)
void CRopeKeyframe::Precache(CEntityPrecacheContext* pContext) {
    Server_EntityInstanceBasePrecache(this, pContext);

    PrecacheMaterial("materials/cable/rope_shadowdepth.vmat", pContext);
    PrecacheMaterial("materials/cable/cable.vmat", pContext);

    const char* pszMaterial = m_strRopeMaterialModel.String() ? m_strRopeMaterialModel.String() : "";

    if (pContext->m_pKeyValues->HasKey(0x5e1a5917u)) {
        int32_t nShader = GetKeyInt(pContext->m_pKeyValues, 0x5e1a5917u, 0);
        if (nShader == 0) {
            pszMaterial = "materials/cable/cable.vmat";
        } else if (nShader == 1) {
            pszMaterial = "materials/cable/rope.vmat";
        } else {
            pszMaterial = "materials/cable/chain.vmat";
        }
    }

    char szFixedMaterial[512];
    if (pContext->m_pKeyValues->HasKey(0x46c3ff17u)) {
        const CEntityKeyValues::KeyValueInfo_t* pVal = FindKeyValue(pContext->m_pKeyValues, 0x46c3ff17u);
        pszMaterial = (pVal->m_nType == 0x1e) ? static_cast<const char*>(pVal->m_pValue) : nullptr;
        if (!V_stristr_fast(pszMaterial, ".vmat")) {
            if (V_stricmp_fast(V_GetFileExtension(pszMaterial), "vmt") == 0) {
                Warning("CRopeKeyframe::Precache:: path '%s' is a vmt! Fixing for now.\n", pszMaterial);
                Server_FormatToBuffer512(szFixedMaterial, "%s", pszMaterial);
                _V_SetExtension(szFixedMaterial, ".vmat", sizeof(szFixedMaterial));
            } else {
                Server_FormatToBuffer512(szFixedMaterial, "%s.vmat", pszMaterial);
            }
            pszMaterial = szFixedMaterial;
        }
    }

    PrecacheMaterial(pszMaterial, pContext);
}
