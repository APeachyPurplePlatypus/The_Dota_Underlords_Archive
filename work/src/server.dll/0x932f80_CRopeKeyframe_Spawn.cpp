// src: RTTI (.?AVCRopeKeyframe@@, .?AVCRopeKeyframeAlias_move_rope@@ in server.dll, vtable slot 7);
//      public Source SDK game/server/rope.cpp CRopeKeyframe::KeyValue / Spawn;
//      str ("materials/cable/cable.vmat", "materials/cable/rope.vmat", "materials/cable/chain.vmat", ".vmat", "%s.vmat");
//      imp (tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z, tier0.dll!V_snprintf).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_rope_keyframe.h"
#include "source2/entity_io.h"
#include "source2/networkvar_plain_member.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

bool VariantToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int32_t* pOut); // src: server.dll:0x22dc00
extern const CEntityKeyValues::KeyValueInfo_t g_EmptyKeyValue;                     // src: server.dll:0x12be988

NETWORK_VAR_CHANGER(CRopeKeyframe, m_RopeFlags)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_fLockedPoints)
NETWORK_VAR_CHANGER(CRopeKeyframe, m_nSegments)

enum {
    ROPE_BARBED    = 0x02,
    ROPE_COLLIDE   = 0x04,
    ROPE_BREAKABLE = 0x10,
    ROPE_NO_WIND   = 0x20,
    ROPE_LOCK_END_POINT = 0x02,
};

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

// server.dll:0x932f80 (1887 B)
void CRopeKeyframe::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);

    if (pKeyValues->HasKey(0x863fd9b5u)) { // Breakable
        if (GetKeyInt(pKeyValues, 0x863fd9b5u, 0) == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
                m_RopeFlags, static_cast<uint16_t>(m_RopeFlags | ROPE_BREAKABLE));
        }
    }

    if (pKeyValues->HasKey(0x466d3672u)) { // Collide
        if (GetKeyInt(pKeyValues, 0x466d3672u, 0) == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
                m_RopeFlags, static_cast<uint16_t>(m_RopeFlags | ROPE_COLLIDE));
        }
    }

    if (pKeyValues->HasKey(0xa419a75bu)) { // Barbed
        if (GetKeyInt(pKeyValues, 0xa419a75bu, 0) == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
                m_RopeFlags, static_cast<uint16_t>(m_RopeFlags | ROPE_BARBED));
        }
    }

    if (pKeyValues->HasKey(0x5d32eff5u)) { // NoWind
        if (GetKeyInt(pKeyValues, 0x5d32eff5u, 0) == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_RopeFlags>(
                m_RopeFlags, static_cast<uint16_t>(m_RopeFlags | ROPE_NO_WIND));
        }
    }

    if (pKeyValues->HasKey(0xc027c2cau)) { // Dangling
        if (GetKeyInt(pKeyValues, 0xc027c2cau, 0) == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_fLockedPoints>(
                m_fLockedPoints, static_cast<uint8_t>(m_fLockedPoints & ~ROPE_LOCK_END_POINT));
        }
    }

    if (pKeyValues->HasKey(0x1cf1719cu)) { // Type
        int32_t nType = GetKeyInt(pKeyValues, 0x1cf1719cu, 0);
        if (nType == 0) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_nSegments>(m_nSegments, static_cast<int8_t>(10));
        } else if (nType == 1) {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_nSegments>(m_nSegments, static_cast<int8_t>(4));
        } else {
            SetNetworkVar<CRopeKeyframe_NetworkVar_m_nSegments>(m_nSegments, static_cast<int8_t>(2));
        }
    }

    if (pKeyValues->HasKey(0x5e1a5917u)) { // RopeShader
        int32_t nShader = GetKeyInt(pKeyValues, 0x5e1a5917u, 0);
        if (nShader == 0) {
            m_strRopeMaterialModel = AllocPooledString("materials/cable/cable.vmat");
        } else if (nShader == 1) {
            m_strRopeMaterialModel = AllocPooledString("materials/cable/rope.vmat");
        } else {
            m_strRopeMaterialModel = AllocPooledString("materials/cable/chain.vmat");
        }
    }

    if (pKeyValues->HasKey(0x46c3ff17u)) { // RopeMaterial
        const CEntityKeyValues::KeyValueInfo_t* pVal = FindKeyValue(pKeyValues, 0x46c3ff17u);
        const char* pszMaterial = (pVal->m_nType == 0x1e) ? static_cast<const char*>(pVal->m_pValue) : nullptr;
        if (V_stristr_fast(pszMaterial, ".vmat")) {
            CUtlSymbolLarge iszMaterial = g_pGameEntitySystem->AllocPooledString(pszMaterial);
            m_strRopeMaterialModel = iszMaterial;
        } else {
            char szFixedMaterial[512];
            V_snprintf(szFixedMaterial, sizeof(szFixedMaterial), "%s.vmat", pszMaterial);
            CUtlSymbolLarge iszMaterial = g_pGameEntitySystem->AllocPooledString(szFixedMaterial);
            m_strRopeMaterialModel = iszMaterial;
        }
    }
}
