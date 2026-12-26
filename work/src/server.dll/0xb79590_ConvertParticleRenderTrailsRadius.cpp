// src: str "C_OP_RenderTrails", "m_flRadiusTaper", "m_flRadiusScale", "m_nType", "PF_TYPE_LITERAL", "m_flLiteralValue"
//      server.dll:0xb79590 (1220 B, 3-chunk): kv3lib particle format conversion that turns the
//      C_OP_RenderTrails m_flRadiusTaper / m_flRadiusScale pair into PF_TYPE_LITERAL particle floats.
//      The function name is descriptive (from the class/member strings); the real name is not in the binary.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "../../include/source2/tier1/kv3.h"

int ConvertParticleRenderTrailsRadius(CKV3FormatConversionContext* pCtx) { // src: server.dll:0xb79590
    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pOp = it.Current();
        if (!IsKV3ObjectOfClass(pOp, "C_OP_RenderTrails")) {
            continue;
        }
        float flRadiusTaper = pOp->GetMemberFloat(CKV3MemberName(0x400f3e2au, "m_flRadiusTaper"), 1.0f);
        float flRadiusScale = 1.0f;
        bool bLiteral = true;
        KeyValues3* pScale = pOp->FindMemberStatic(0xcad502afu, "m_flRadiusScale");
        if (pScale && pScale->GetType() == 9) {
            const char* pszType = pScale->GetMemberStringRaw(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
            float flLiteral = pScale->GetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), 1.0f);
            bLiteral = strcmp(pszType, "PF_TYPE_LITERAL") == 0;
            if (bLiteral) {
                flRadiusScale = flLiteral;
            }
        } else {
            flRadiusScale = pOp->GetMemberFloat(CKV3MemberName(0xcad502afu, "m_flRadiusScale"), 1.0f);
        }
        if (!bLiteral) {
            continue;
        }
        if (flRadiusTaper != 0.0f) {
            if (flRadiusScale == 0.0f) {
                continue;
            }
            pOp->RemoveMember(CKV3MemberName(0x400f3e2au, "m_flRadiusTaper"));
            pOp->RemoveMember(CKV3MemberName(0xcad502afu, "m_flRadiusScale"));
            KeyValues3* pNewTaper = pOp->FindOrCreateMember(CKV3MemberName(0x400f3e2au, "m_flRadiusTaper"), false);
            KeyValues3* pNewScale = pOp->FindOrCreateMember(CKV3MemberName(0xcad502afu, "m_flRadiusScale"), false);
            float flInvTaper = 1.0f / flRadiusTaper;
            pNewTaper->SetToEmptyTable();
            pNewTaper->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
            pNewTaper->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flInvTaper);
            pNewScale->SetToEmptyTable();
            pNewScale->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
            pNewScale->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flRadiusScale * flRadiusTaper);
        } else {
            pOp->RemoveMember(CKV3MemberName(0x400f3e2au, "m_flRadiusTaper"));
            pOp->RemoveMember(CKV3MemberName(0xcad502afu, "m_flRadiusScale"));
            KeyValues3* pNewTaper = pOp->FindOrCreateMember(CKV3MemberName(0x400f3e2au, "m_flRadiusTaper"), false);
            KeyValues3* pNewScale = pOp->FindOrCreateMember(CKV3MemberName(0xcad502afu, "m_flRadiusScale"), false);
            SetParticleFloatLiteral(pNewTaper, 100.0f);
            SetParticleFloatLiteral(pNewScale, flRadiusScale * 0.01f);
        }
    }
    return 1;
}
