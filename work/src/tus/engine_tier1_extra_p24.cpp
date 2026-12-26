// src: imp:tier0.dll!V_sscanf, imp:tier0.dll!g_pMemAlloc, imp:vstdlib.dll!V_CompareNameWithWildcards;
//      str "%g %g %g %g", " MB", " KB";
//      verified against server.dll:0xb337c0, 0xbfa100, 0xb19510, 0xb19600, 0xb4e120,
//                                  0xb316b0, 0xb318c0 &
//                       client.dll:0xa60b20, 0xc1e070, 0xa68610, 0xa68700, 0xa9da70,
//                                  0xa5efc0, 0xa5f1d0.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#define SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE 1 // legacy: CUtlSymbolLarge locals filled through out-parameters (work/notes/legacy-header-users.md)
#include "source2/engine_tier1_extra_p24.h"

// 1. ParseQuaternionOrAngles (server:0xb337c0 / client:0xa60b20, 161 B x2)
bool ParseQuaternionOrAngles(const char* pszText, Quaternion& outQuat) {
    if (pszText) {
        int nParsed = V_sscanf(pszText, "%g %g %g %g", &outQuat.x, &outQuat.y, &outQuat.z, &outQuat.w);
        if (nParsed == 4) {
            return true;
        }
        if (nParsed == 3) {
            QAngle ang;
            ang.x = outQuat.x;
            ang.y = outQuat.y;
            ang.z = outQuat.z;
            AngleQuaternionPair(ang, outQuat);
            return true;
        }
    }
    outQuat = g_quatIdentityParse;
    return false;
}

// 3. CEntityInstanceScriptOps::InputRunScriptCode (server:0xb19510 / client:0xa68610, 127 B x2)
void CEntityInstanceScriptOps::InputRunScriptCode(const CEntityInputPacket& inputdata) {
    const CVariantBase<CVariantDefaultAllocator>* pVar = inputdata.m_pVar;
    const char* pszCode;
    if (pVar->m_type == 0x1E) {
        memcpy(&pszCode, &pVar->m_u64, sizeof(pszCode));
    } else if (pVar->m_type == 2) {
        const char* pszRaw;
        memcpy(&pszRaw, &pVar->m_u64, sizeof(pszRaw));
        pszCode = pszRaw ? pszRaw : "";
    } else {
        pVar->ToString(g_szScriptInputScratch, sizeof(g_szScriptInputScratch));
        pszCode = g_szScriptInputScratch;
    }
    if (!m_pEntityComponentList) {
        EnsureScriptComponent();
    }
    RunEntityScriptCode(&g_ScriptEntityManager, pszCode, m_pEntityComponentList, true);
}

// 4. CEntityInstanceScriptOps::OnDormantStateChanged (server:0xb19600 / client:0xa68700, 122 B x2)
void CEntityInstanceScriptOps::OnDormantStateChanged(int32_t nOldState, int32_t nNewState) {
    bool bWasDormant = (nOldState == 1);
    g_bEntityDormancyDirty = true;
    CEntityIdentity* pIdent = m_pEntity;
    bool bIsDormant = (nNewState == 1);
    if (bWasDormant != bIsDormant) {
        if (bIsDormant) {
            MoveEntityIdentityToDormant(g_pEntitySystem, pIdent);
            NotifyClassEntityDormant(m_pEntity->m_pClass, pIdent);
        } else {
            MoveEntityIdentityToActive(g_pEntitySystem, pIdent);
            NotifyClassEntityActive(m_pEntity->m_pClass, pIdent);
        }
    }
}

// 5. CEntityClassFactory::AllocZeroedInstance (server:0xb316b0 / client:0xa5efc0, 75 B x2)
void* CEntityClassFactory::AllocZeroedInstance() const {
    uint32_t nSize = (*m_pClassMeta->m_ppLayout)->m_nInstanceSize;
    void* pMem = g_pMemAlloc->Alloc(nSize);
    memset(pMem, 0, nSize);
    return pMem;
}

// 6. CEntityDesignerDesc::MatchesWildcardName (server:0xb318c0 / client:0xa5f1d0, 47 B x2, exact-refs)
bool CEntityDesignerDesc::MatchesWildcardName(const char* pszPattern) const {
    return V_CompareNameWithWildcards(pszPattern, m_pszDesignerName ? m_pszDesignerName : "", false) == 0;
}
