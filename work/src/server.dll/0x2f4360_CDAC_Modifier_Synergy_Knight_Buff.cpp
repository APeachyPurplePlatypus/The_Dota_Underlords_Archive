// src: RTTI CDAC_Modifier_Synergy_Knight_Buff (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdce878;
//      OnCreated slot 68 = 0x2f3ee0)
// src: str "physical_reduction", "magical_reduction" (OnCreated KeyValues keys)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#include "include/dac_modifier_handles.h"
#include "include/dac_unit_origin.h"
#include "source2/mathlib/vector_inlines.h"

static const float k_flBehindCosine = 0.64278764f; // the cosine of 50 degrees

// src: public Source SDK mathlib/mathlib.h DotProduct(const float*, const float*)
inline float DotProduct(const float* v1, const float* v2) { return v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2]; }

// guess: name (public SDK CBaseEntity::GetAbsAngles); the scene node is brought up to date first. Also expanded in server.dll:0x15af60
inline const QAngle& UnitAngles(const CDAC_NPC* pUnit)
{
    CGameSceneNode* pNode = pUnit->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier_Synergy {
public:
    // server.dll:0x2f4150: the buff protects against this attacker (both handlers gate on it); name unknown.
    bool FUN_2f4150(CDAC_NPC* pAttacker);

    // src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION; registered at +0x2c0
    //      by FUN_2f3ec0
    CModifierFunctionResult GetModifierMagicalResistanceDirectModification(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE; registered at +0x248
    //      by FUN_2f3ec0
    CModifierFunctionResult GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params);

    int32_t m_nPhysicalReduction; // +0x850 str "physical_reduction"
    int32_t m_nMagicalReduction;  // +0x854 str "magical_reduction"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Knight_Buff, m_nMagicalReduction) == 0x854, "+0x854");

// server.dll:0x2f4150 (447 B). False for an attacker who stands within 50 degrees of the line behind the unit.
bool CDAC_Modifier_Synergy_Knight_Buff::FUN_2f4150(CDAC_NPC* pAttacker)
{
    if (pAttacker) {
        Vector vecForward;
        AngleVectors(UnitAngles(GetParentUnit(this)), &vecForward, nullptr, nullptr);
        vecForward.z = 0.0f;
        VectorNormalize(vecForward);

        Vector vecToParent = UnitOrigin(GetParentUnit(this)) - UnitOrigin(pAttacker);
        vecToParent.z = 0.0f;
        VectorNormalize(vecToParent);

        if (DotProduct(vecForward.Base(), vecToParent.Base()) >= k_flBehindCosine)
            return false;
    }
    return true;
}

// server.dll:0x2f4360 (181 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight_Buff::GetModifierMagicalResistanceDirectModification(const CModifierParams& params)
{
    if (!FUN_2f4150(ToDACNPC(EntityFromHandle(params.hattacker))))
        return 0.0f;
    return (float)m_nMagicalReduction;
}

// server.dll:0x2f4420 (188 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight_Buff::GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params)
{
    if (!FUN_2f4150(ToDACNPC(EntityFromHandle(params.hattacker))))
        return 0.0f;
    return (float)-m_nPhysicalReduction;
}
