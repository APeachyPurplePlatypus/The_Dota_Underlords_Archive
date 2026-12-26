// src: RTTI CDAC_Modifier_DragonKnight_FrostBreath_Slow (base CDAC_Modifier; vtable server.dll:0xca2b50);
//      str "frost_bonus_movement_speed", "frost_bonus_attack_speed" (OnCreated server.dll:0x0e1db0);
//      schema enum modifierfunction MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE (+0x148),
//      MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8) (registered by DeclareFunctions server.dll:0x0e1e00).
// Recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src

#include "include/dac_modifier_events.h"

// src: guess - checks whether the unit has MODIFIER_PROPERTY_IS_ILLUSION == 1.0f via its modifier manager (server.dll:0x2b1cd0)
bool IsUnitIllusion(CDAC_NPC* pUnit);

// src: guess - resolves CDAC_Modifier::m_hCaster directly through g_pEntityList (unsplit w184 lookup form);
//      calling GetCaster() twice in `if (GetCaster() && IsUnitIllusion(GetCaster()))` matches macOS libserver.dylib
//      0x35ddd0/0x35de20 (two calls to CDAC_Modifier::GetCaster) and produces the shipped rcx/rax register allocation.
static inline CDAC_NPC* GetCasterUnit(const CDAC_Modifier* pModifier)
{
    if (pModifier->m_hCaster.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(pModifier->m_hCaster);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != pModifier->m_hCaster.m_Index)
        return nullptr;
    return ToDACNPC(pIdentity->m_pInstance);
}

class CDAC_Modifier_DragonKnight_FrostBreath_Slow : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params);
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);

    int32_t m_nFrostBonusMovementSpeed; // +0x840 str "frost_bonus_movement_speed"
    int32_t m_nFrostBonusAttackSpeed;   // +0x844 str "frost_bonus_attack_speed"
};
static_assert(offsetof(CDAC_Modifier_DragonKnight_FrostBreath_Slow, m_nFrostBonusMovementSpeed) == 0x840, "m_nFrostBonusMovementSpeed");
static_assert(offsetof(CDAC_Modifier_DragonKnight_FrostBreath_Slow, m_nFrostBonusAttackSpeed) == 0x844, "m_nFrostBonusAttackSpeed");

// server.dll:0x0e1e20 (156 B)
// src: schema enum modifierfunction MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE (+0x148); registered by DeclareFunctions (0x0e1e00)
CModifierFunctionResult CDAC_Modifier_DragonKnight_FrostBreath_Slow::GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params)
{
    if (GetCasterUnit(this) && IsUnitIllusion(GetCasterUnit(this)))
        return 0.0f;
    return (float)m_nFrostBonusMovementSpeed;
}

// server.dll:0x0e1ec0 (156 B)
// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by DeclareFunctions (0x0e1e00)
CModifierFunctionResult CDAC_Modifier_DragonKnight_FrostBreath_Slow::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (GetCasterUnit(this) && IsUnitIllusion(GetCasterUnit(this)))
        return 0.0f;
    return (float)m_nFrostBonusAttackSpeed;
}
