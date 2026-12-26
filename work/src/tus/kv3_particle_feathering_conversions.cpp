// src: host.dll:0x2948b0 (MatchesParticleNodeRule), 0x2956b0 (ConvertParticleDepthFeathering)
//      str "m_Renderers", "m_bParticleFeathering", "m_nFeatheringMode",
//          "PARTICLE_DEPTH_FEATHERING_ON_OPTIONAL", "PARTICLE_DEPTH_FEATHERING_OFF"
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_particle_feathering_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

bool MatchesParticleNodeRule(const KeyValues3* pKV) { // src: host.dll:0x2948b0 (300B x3)
    bool bResult = false;
    for (unsigned int i = 0; i < 42; ++i) {
        const ParticleRuleEntry_t& entry = g_ParticleNodeRules[i];
        if (IsKV3ObjectOfClass(pKV, entry.m_pszClassName)) {
            switch (entry.m_nMode) {
            case 0:
                bResult = true;
                break;
            case 1:
                bResult = (pKV->GetMemberBoolChecked(CKV3MemberNameChecked(entry.m_pszMemberName), false) == (entry.m_nExpectedVal != 0));
                break;
            case 2:
                bResult = (pKV->GetMemberIntChecked(CKV3MemberNameChecked(entry.m_pszMemberName), 0) == entry.m_nExpectedVal);
                break;
            default:
                break;
            }
            break;
        }
    }
    return bResult;
}

int ConvertParticleDepthFeathering(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2956b0 (381B x3, 3-chunk)
    uint32_t nRenderersHash = MakeKV3StringToken("m_Renderers");
    KeyValues3* pRenderers = pCtx->m_pRoot->FindMemberStatic(nRenderersHash, "m_Renderers");
    if (pRenderers) {
        for (int i = pRenderers->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pElem = pRenderers->GetArrayElementChecked(i);
            if (pElem->FindMemberStatic(0xbca4400bu, "m_bParticleFeathering")) {
                bool bFeather = pElem->GetMemberBool(CKV3MemberName(0xbca4400bu, "m_bParticleFeathering"), false);
                pElem->RemoveMember(CKV3MemberName(0xbca4400bu, "m_bParticleFeathering"));
                pElem->SetMemberString(
                    CKV3MemberName(0xae2ab40bu, "m_nFeatheringMode"),
                    bFeather ? "PARTICLE_DEPTH_FEATHERING_ON_OPTIONAL" : "PARTICLE_DEPTH_FEATHERING_OFF");
            }
        }
    }
    return 1;
}
