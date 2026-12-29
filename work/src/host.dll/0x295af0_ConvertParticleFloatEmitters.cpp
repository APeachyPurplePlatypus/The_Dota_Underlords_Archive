// src: host.dll:0x295af0 (ConvertParticleOpStrength, 1029 B 3-chunk, 3-DLL shared)
//      host.dll:0x296010 (ConvertParticleContinuousEmitter, 1073 B 3-chunk, 3-DLL shared)
//      host.dll:0x296450 (ConvertParticleInstantaneousEmitter, 1152 B 3-chunk, 3-DLL shared)
// Source 2 Tier1 kv3lib particle float format conversions.

#include "source2/tier1/kv3.h"

// Same layout as CKV3TreeIterator in tier1/kv3.h with an out-of-line destructor declaration
// matching host.dll:0x28cce0 (called out-of-line at each conversion epilogue).
struct CKV3TreeIteratorScoped {
    CUtlVectorFixedGrowableKV3<CKV3TreeIterEntry, 4> m_vecStack;

    explicit CKV3TreeIteratorScoped(KeyValues3* pRoot);
    ~CKV3TreeIteratorScoped();
    bool IsValid() const;
    KeyValues3* Current() const;
    void Advance();
};
static_assert(sizeof(CKV3TreeIteratorScoped) == sizeof(CKV3TreeIterator), "CKV3TreeIteratorScoped size");

int ConvertParticleOpStrength(CKV3FormatConversionContext* pCtx) {
    for (CKV3TreeIteratorScoped it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        int nScaleCP = pKV->GetMemberInt(CKV3MemberName(0x099c88c3u, "m_nOpScaleCP"), -1);
        int nScaleSeed = pKV->GetMemberInt(CKV3MemberName(0xeff41abfu, "m_nOpStrengthScaleSeed"), 0);
        float flMinScale = pKV->GetMemberFloat(CKV3MemberName(0x615f406bu, "m_flOpStrengthMinScale"), 1.0f);
        float flMaxScale = pKV->GetMemberFloat(CKV3MemberName(0x0a11d90fu, "m_flOpStrengthMaxScale"), 1.0f);

        if (nScaleCP > -1 || (nScaleSeed != 0 && (flMinScale != 1.0f || flMaxScale != 1.0f))) {
            KeyValues3* pStrength = pKV->FindOrCreateMember(CKV3MemberName(0xa0393620u, "m_flOpStrength"));
            int nScaleCPComp = pKV->GetMemberInt(CKV3MemberName(0x1dcc6aa8u, "m_nScaleCPComponent"), 0);
            if (nScaleCP > -1) {
                pStrength->SetToEmptyTable();
                pStrength->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_CONTROL_POINT_COMPONENT");
                pStrength->SetMemberInt(CKV3MemberName(0x5ea2ca0cu, "m_nControlPoint"), nScaleCP);
                pStrength->SetMemberInt(CKV3MemberName(0x89f40ab6u, "m_nVectorComponent"), nScaleCPComp);
                pStrength->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_REMAP");
                pStrength->SetMemberFloat(CKV3MemberName(0x51b1da56u, "m_flInput0"), 0.0f);
                pStrength->SetMemberFloat(CKV3MemberName(0x9d803b07u, "m_flInput1"), 1.0f);
                pStrength->SetMemberFloat(CKV3MemberName(0x0d1cbc18u, "m_flOutput0"), 0.0f);
                pStrength->SetMemberFloat(CKV3MemberName(0xecc2dc5fu, "m_flOutput1"), 1.0f);
            } else if (nScaleSeed != 0) {
                SetParticleFloatRandomUniform(pStrength, flMinScale, flMaxScale, "PF_RANDOM_MODE_VARYING");
            }
        }

        pKV->RemoveMember(CKV3MemberName(0x099c88c3u, "m_nOpScaleCP"));
        pKV->RemoveMember(CKV3MemberName(0x1dcc6aa8u, "m_nScaleCPComponent"));
        pKV->RemoveMember(CKV3MemberName(0xeff41abfu, "m_nOpStrengthScaleSeed"));
        pKV->RemoveMember(CKV3MemberName(0x615f406bu, "m_flOpStrengthMinScale"));
        pKV->RemoveMember(CKV3MemberName(0x0a11d90fu, "m_flOpStrengthMaxScale"));
    }
    return 1;
}

int ConvertParticleContinuousEmitter(CKV3FormatConversionContext* pCtx) {
    for (CKV3TreeIteratorScoped it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (IsKV3ObjectOfClass(pKV, "C_OP_ContinuousEmitter")) {
            float flDuration = pKV->GetMemberFloat(CKV3MemberName(0x20306281u, "m_flEmissionDuration"), 0.0f);
            float flStartTime = pKV->GetMemberFloat(CKV3MemberName(0x4306b4abu, "m_flStartTime"), 0.0f);
            float flEmitRate = pKV->GetMemberFloat(CKV3MemberName(0xafbf4fc0u, "m_flEmitRate"), 100.0f);
            int nScaleCP = pKV->GetMemberInt(CKV3MemberName(0xc8996c13u, "m_nScaleControlPoint"), -1);
            int nScaleCPField = pKV->GetMemberInt(CKV3MemberName(0x781e6c4cu, "m_nScaleControlPointField"), 0);

            pKV->RemoveMember(CKV3MemberName(0x20306281u, "m_flEmissionDuration"));
            pKV->RemoveMember(CKV3MemberName(0x4306b4abu, "m_flStartTime"));
            pKV->RemoveMember(CKV3MemberName(0xafbf4fc0u, "m_flEmitRate"));
            pKV->RemoveMember(CKV3MemberName(0xc8996c13u, "m_nScaleControlPoint"));
            pKV->RemoveMember(CKV3MemberName(0x781e6c4cu, "m_nScaleControlPointField"));

            KeyValues3* pDur = pKV->FindOrCreateMember(CKV3MemberName(0x20306281u, "m_flEmissionDuration"));
            pDur->SetToEmptyTable();
            pDur->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
            pDur->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flDuration);

            KeyValues3* pStart = pKV->FindOrCreateMember(CKV3MemberName(0x4306b4abu, "m_flStartTime"));
            pStart->SetToEmptyTable();
            pStart->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
            pStart->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flStartTime);

            KeyValues3* pRate = pKV->FindOrCreateMember(CKV3MemberName(0xafbf4fc0u, "m_flEmitRate"));
            if (nScaleCP > -1) {
                SetParticleFloatControlPointComponent(pRate, nScaleCP, nScaleCPField);
                pRate->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_MULT");
                pRate->SetMemberFloat(CKV3MemberName(0x8cadb01au, "m_flMultFactor"), flEmitRate);
            } else {
                SetParticleFloatLiteral(pRate, flEmitRate);
            }
        }
    }
    return 1;
}

int ConvertParticleInstantaneousEmitter(CKV3FormatConversionContext* pCtx) {
    for (CKV3TreeIteratorScoped it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (IsKV3ObjectOfClass(pKV, "C_OP_InstantaneousEmitter")) {
            int nEmit = pKV->GetMemberInt(CKV3MemberName(0xf3389877u, "m_nParticlesToEmit"), 100);
            float flStartTime = pKV->GetMemberFloat(CKV3MemberName(0x4306b4abu, "m_flStartTime"), 0.0f);
            int nMinEmit = pKV->GetMemberInt(CKV3MemberName(0x39a4aa84u, "m_nMinParticlesToEmit"), -1);
            float flStartTimeMax = pKV->GetMemberFloat(CKV3MemberName(0x28f2b896u, "m_flStartTimeMax"), -1.0f);
            int nScaleCP = pKV->GetMemberInt(CKV3MemberName(0xc8996c13u, "m_nScaleControlPoint"), -1);
            int nScaleCPField = pKV->GetMemberInt(CKV3MemberName(0x781e6c4cu, "m_nScaleControlPointField"), 0);

            pKV->RemoveMember(CKV3MemberName(0x39a4aa84u, "m_nMinParticlesToEmit"));
            pKV->RemoveMember(CKV3MemberName(0xf3389877u, "m_nParticlesToEmit"));
            pKV->RemoveMember(CKV3MemberName(0x4306b4abu, "m_flStartTime"));
            pKV->RemoveMember(CKV3MemberName(0x28f2b896u, "m_flStartTimeMax"));
            pKV->RemoveMember(CKV3MemberName(0xc8996c13u, "m_nScaleControlPoint"));
            pKV->RemoveMember(CKV3MemberName(0x781e6c4cu, "m_nScaleControlPointField"));

            KeyValues3* pStart = pKV->FindOrCreateMember(CKV3MemberName(0x4306b4abu, "m_flStartTime"));
            if (flStartTimeMax > -1.0f && flStartTime != flStartTimeMax) {
                SetParticleFloatRandomUniform(pStart, flStartTime, flStartTimeMax, "PF_TYPE_RANDOM_UNIFORM");
            } else {
                pStart->SetToEmptyTable();
                pStart->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
                pStart->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flStartTime);
            }

            KeyValues3* pEmit = pKV->FindOrCreateMember(CKV3MemberName(0xf3389877u, "m_nParticlesToEmit"));
            if (nScaleCP > -1) {
                SetParticleFloatControlPointComponent(pEmit, nScaleCP, nScaleCPField);
                if (nMinEmit > -1 && nMinEmit != nEmit) {
                    SetParticleFloatRemap(pEmit, 0.0f, 1.0f, static_cast<float>(nMinEmit), static_cast<float>(nEmit));
                } else {
                    pEmit->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_MULT");
                    pEmit->SetMemberFloat(CKV3MemberName(0x8cadb01au, "m_flMultFactor"), static_cast<float>(nEmit));
                }
            } else if (nMinEmit > -1) {
                SetParticleFloatRandomUniform(pEmit, static_cast<float>(nMinEmit), static_cast<float>(nEmit), "PF_TYPE_RANDOM_UNIFORM");
            } else {
                SetParticleFloatLiteral(pEmit, static_cast<float>(nEmit));
            }
        }
    }
    return 1;
}
