// src: host.dll:0x2997d0 (SetParticleFloatRemap), 0x2998d0 (SetParticleFloatControlPointComponent),
//      0x299990 (SetParticleFloatLiteral), 0x299a20 (SetParticleFloatRandomUniform)
//      str "PF_MAP_TYPE_REMAP", "PF_TYPE_CONTROL_POINT_COMPONENT", "PF_TYPE_LITERAL",
//          "PF_TYPE_RANDOM_UNIFORM" (3-DLL shared KV3 particle float setter helpers)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_particle_float_helpers.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

void SetParticleFloatRemap(KeyValues3* pKV, float flIn0, float flIn1, float flOut0, float flOut1) { // src: host.dll:0x2997d0 (245B x3)
    pKV->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_REMAP");
    pKV->SetMemberFloat(CKV3MemberName(0x51b1da56u, "m_flInput0"), flIn0);
    pKV->SetMemberFloat(CKV3MemberName(0x9d803b07u, "m_flInput1"), flIn1);
    pKV->SetMemberFloat(CKV3MemberName(0x0d1cbc18u, "m_flOutput0"), flOut0);
    pKV->SetMemberFloat(CKV3MemberName(0xecc2dc5fu, "m_flOutput1"), flOut1);
}

void SetParticleFloatControlPointComponent(KeyValues3* pKV, int nControlPoint, int nComponent) { // src: host.dll:0x2998d0 (179B x3)
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_CONTROL_POINT_COMPONENT");
    pKV->SetMemberInt(CKV3MemberName(0x5ea2ca0cu, "m_nControlPoint"), nControlPoint);
    pKV->SetMemberInt(CKV3MemberName(0x89f40ab6u, "m_nVectorComponent"), nComponent);
}

void SetParticleFloatLiteral(KeyValues3* pKV, float flVal) { // src: host.dll:0x299990 (132B x3)
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
    pKV->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flVal);
}

void SetParticleFloatRandomUniform(KeyValues3* pKV, float flMin, float flMax, const char* pszRandomMode) { // src: host.dll:0x299a20 (229B x3)
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_RANDOM_UNIFORM");
    pKV->SetMemberFloat(CKV3MemberName(0x849bf7aau, "m_flRandomMin"), flMin);
    pKV->SetMemberFloat(CKV3MemberName(0x907893ffu, "m_flRandomMax"), flMax);
    pKV->SetMemberString(CKV3MemberName(0x2faf3d64u, "m_nRandomMode"), pszRandomMode);
}
