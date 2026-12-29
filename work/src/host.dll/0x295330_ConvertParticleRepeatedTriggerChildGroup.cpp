// src: host.dll:0x295330 (ConvertParticleRepeatedTriggerChildGroup, 889 B 3-chunk, 3-DLL shared)
//      str "C_OP_RepeatedTriggerChildGroup", "m_flClusterRefireTimeMin", "m_flClusterRefireTimeMax",
//          "m_nClusterSizeMin", "m_nClusterSizeMax", "m_flClusterCooldownMin", "m_flClusterCooldownMax",
//          "PF_RANDOM_MODE_VARYING", "m_flClusterRefireTime", "m_flClusterSize", "m_flClusterCooldown"
// Source 2 Tier1 kv3lib particle format conversion.

#include "source2/tier1/kv3.h"

// Same layout as CKV3TreeIterator in tier1/kv3.h with an out-of-line destructor declaration
// matching host.dll:0x28cce0 (called out-of-line at epilogue 0x295696).
struct CKV3TreeIteratorScoped {
    CUtlVectorFixedGrowableKV3<CKV3TreeIterEntry, 4> m_vecStack;

    explicit CKV3TreeIteratorScoped(KeyValues3* pRoot);
    ~CKV3TreeIteratorScoped();
    bool IsValid() const;
    KeyValues3* Current() const;
    void Advance();
};
static_assert(sizeof(CKV3TreeIteratorScoped) == sizeof(CKV3TreeIterator), "CKV3TreeIteratorScoped size");

int ConvertParticleRepeatedTriggerChildGroup(CKV3FormatConversionContext* pCtx) {
    for (CKV3TreeIteratorScoped it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (IsKV3ObjectOfClass(pKV, "C_OP_RepeatedTriggerChildGroup")) {
            float flRefireMin = pKV->GetMemberFloat(CKV3MemberName(0xb536d9f6u, "m_flClusterRefireTimeMin"), 0.0f);
            float flRefireMax = pKV->GetMemberFloat(CKV3MemberName(0x351162f7u, "m_flClusterRefireTimeMax"), 0.0f);
            float flSizeMin = pKV->GetMemberFloat(CKV3MemberName(0xc361104fu, "m_nClusterSizeMin"), 0.0f);
            float flSizeMax = pKV->GetMemberFloat(CKV3MemberName(0x13465a22u, "m_nClusterSizeMax"), 0.0f);
            float flCooldownMin = pKV->GetMemberFloat(CKV3MemberName(0xfae4dac6u, "m_flClusterCooldownMin"), 0.0f);
            float flCooldownMax = pKV->GetMemberFloat(CKV3MemberName(0xaa64fe6bu, "m_flClusterCooldownMax"), 0.0f);

            pKV->RemoveMember(CKV3MemberName(0xb536d9f6u, "m_flClusterRefireTimeMin"));
            pKV->RemoveMember(CKV3MemberName(0x351162f7u, "m_flClusterRefireTimeMax"));
            pKV->RemoveMember(CKV3MemberName(0xc361104fu, "m_nClusterSizeMin"));
            pKV->RemoveMember(CKV3MemberName(0x13465a22u, "m_nClusterSizeMax"));
            pKV->RemoveMember(CKV3MemberName(0xfae4dac6u, "m_flClusterCooldownMin"));
            pKV->RemoveMember(CKV3MemberName(0xaa64fe6bu, "m_flClusterCooldownMax"));

            SetParticleFloatRandomUniform(
                pKV->FindOrCreateMember(CKV3MemberName(0x946b5b15u, "m_flClusterRefireTime")),
                flRefireMin, flRefireMax, "PF_RANDOM_MODE_VARYING");
            SetParticleFloatRandomUniform(
                pKV->FindOrCreateMember(CKV3MemberName(0xee1973beu, "m_flClusterSize")),
                flSizeMin, flSizeMax, "PF_RANDOM_MODE_VARYING");
            SetParticleFloatRandomUniform(
                pKV->FindOrCreateMember(CKV3MemberName(0x6b3ba4feu, "m_flClusterCooldown")),
                flCooldownMin, flCooldownMax, "PF_RANDOM_MODE_VARYING");
        }
    }
    return 1;
}
