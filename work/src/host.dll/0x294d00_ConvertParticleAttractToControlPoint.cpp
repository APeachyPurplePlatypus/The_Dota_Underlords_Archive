// src: host.dll:0x294d00 (ConvertParticleAttractToControlPoint, 1570 B 3-chunk, 3-DLL shared)
//      str "C_OP_AttractToControlPoint", "m_fForceAmount", "m_fForceAmountMin", "m_nScaleCP",
//          "m_nScaleCPField", "m_bRemapPullForceToLife", "m_fLifespanScaleExp", "m_bApplyMinForce",
//          "PF_TYPE_PARTICLE_AGE_NORMALIZED", "PF_MAP_TYPE_REMAP_BIASED", "PF_BIAS_TYPE_EXPONENTIAL"
// Source 2 Tier1 kv3lib particle format conversion.

#include "source2/tier1/kv3.h"

// Same layout as CKV3TreeIterator in tier1/kv3.h with an out-of-line destructor declaration
// matching host.dll:0x28cce0 (called out-of-line at epilogue 0x295312).
struct CKV3TreeIteratorScoped {
    CUtlVectorFixedGrowableKV3<CKV3TreeIterEntry, 4> m_vecStack;

    explicit CKV3TreeIteratorScoped(KeyValues3* pRoot);
    ~CKV3TreeIteratorScoped();
    bool IsValid() const;
    KeyValues3* Current() const;
    void Advance();
};
static_assert(sizeof(CKV3TreeIteratorScoped) == sizeof(CKV3TreeIterator), "CKV3TreeIteratorScoped size");

static inline float ClampFloat(float flVal, float flMin, float flMax) {
    if (flVal < flMin) {
        return flMin;
    }
    if (flVal > flMax) {
        return flMax;
    }
    return flVal;
}

int ConvertParticleAttractToControlPoint(CKV3FormatConversionContext* pCtx) {
    for (CKV3TreeIteratorScoped it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (IsKV3ObjectOfClass(pKV, "C_OP_AttractToControlPoint")) {
            KeyValues3* pForce = pKV->FindOrCreateMember(CKV3MemberName(0x52e19fceu, "m_fForceAmount"));
            KeyValues3* pForceMin = pKV->FindOrCreateMember(CKV3MemberName(0x3f2649efu, "m_fForceAmountMin"));
            if (pForce->GetType() == 5) {
                float flForce = pKV->GetMemberFloat(CKV3MemberName(0x52e19fceu, "m_fForceAmount"), 0.0f);
                int nScaleCP = pKV->GetMemberInt(CKV3MemberName(0x1aa4b044u, "m_nScaleCP"), -1);
                int nScaleCPField = pKV->GetMemberInt(CKV3MemberName(0x2d00a228u, "m_nScaleCPField"), 0);
                bool bRemapToLife = pKV->GetMemberBool(CKV3MemberName(0x75c2451eu, "m_bRemapPullForceToLife"), false);
                float flForceMin = pKV->GetMemberFloat(CKV3MemberName(0x3f2649efu, "m_fForceAmountMin"), 0.0f);
                float flExp = pKV->GetMemberFloat(CKV3MemberName(0xac7c8359u, "m_fLifespanScaleExp"), 1.0f);

                pKV->RemoveMember(CKV3MemberName(0x1aa4b044u, "m_nScaleCP"));
                pKV->RemoveMember(CKV3MemberName(0x2d00a228u, "m_nScaleCPField"));
                pKV->RemoveMember(CKV3MemberName(0x75c2451eu, "m_bRemapPullForceToLife"));
                pKV->RemoveMember(CKV3MemberName(0xac7c8359u, "m_fLifespanScaleExp"));
                pKV->SetMemberBool(CKV3MemberName(0xd4237f96u, "m_bApplyMinForce"), false);

                if (bRemapToLife) {
                    pForce->SetToEmptyTable();
                    pForce->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_PARTICLE_AGE_NORMALIZED");
                    if (flExp != 1.0f) {
                        flExp = static_cast<float>(static_cast<int>(flExp * 4.0f)) / 4.0f;
                        pForce->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_REMAP_BIASED");
                        pForce->SetMemberFloat(CKV3MemberName(0x51b1da56u, "m_flInput0"), 0.0f);
                        pForce->SetMemberFloat(CKV3MemberName(0x9d803b07u, "m_flInput1"), 1.0f);
                        pForce->SetMemberFloat(CKV3MemberName(0x0d1cbc18u, "m_flOutput0"), 0.0f);
                        pForce->SetMemberFloat(CKV3MemberName(0xecc2dc5fu, "m_flOutput1"), flForce);
                        pForce->SetMemberString(CKV3MemberName(0x1c479950u, "m_nBiasType"), "PF_BIAS_TYPE_EXPONENTIAL");
                        float flBias;
                        if (flExp < 1.0f) {
                            flBias = 1.0f - ClampFloat(flExp, 0.0f, 1.0f);
                        } else {
                            flBias = -ClampFloat((flExp - 1.0f) / 19.0f, 0.0f, 1.0f);
                        }
                        pForce->SetMemberFloat(CKV3MemberName(0xbb08ab1eu, "m_flBiasParameter"), flBias);
                    } else {
                        SetParticleFloatRemap(pForce, 0.0f, 1.0f, 0.0f, flForce);
                    }
                    pKV->SetMemberBool(CKV3MemberName(0xd4237f96u, "m_bApplyMinForce"), true);
                    SetParticleFloatLiteral(pForceMin, flForceMin);
                } else if (nScaleCP != -1) {
                    SetParticleFloatControlPointComponent(pForce, nScaleCP, nScaleCPField);
                    pForce->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_MULT");
                    pForce->SetMemberFloat(CKV3MemberName(0x8cadb01au, "m_flMultFactor"), flForce);
                } else {
                    SetParticleFloatLiteral(pForce, flForce);
                }
            }
        }
    }
    return 1;
}
