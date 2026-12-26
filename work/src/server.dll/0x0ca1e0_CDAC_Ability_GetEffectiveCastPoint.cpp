// src: RTTI - CDAC_Ability slot 234, inherited by CDAC_Ability_Enno_PoisonSpin.
#include "include/h6_dac_modifier_function_sums.h"
#include <float.h>

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50

// src: guess - locate the handler list for a registered modifier property.
static auto* GetModifierHandlers(CDAC_ModifierManager* manager, modifierfunction property)
{
    uint8_t index = manager->m_iFunctionHandlerList[property];
    return index == 0xff ? nullptr : &manager->m_vecFunctionHandlers[index];
}

// src: guess - minimum nonzero value returned by the registered handlers.
static float GetMinimumModifierValue(CDAC_ModifierManager* manager, modifierfunction property)
{
    if (!manager->HasFunctionHandlers(property))
        return 0.0f;

    auto* handlers = GetModifierHandlers(manager, property);
    if (!handlers)
        return 0.0f;

    CModifierFunctionResult minimum(FLT_MAX);
    auto* end = handlers->Base() + handlers->Count();
    for (auto* handler = handlers->Base(); handler != end; ++handler) {
        auto result = (handler->m_pModifier->*handler->m_pfnHandler)(g_DefaultModifierParams);
        if (result.m_flValue == 0.0f || minimum.m_flValue < result.m_flValue)
            continue;
        minimum = result;
    }
    return minimum.m_flValue == FLT_MAX ? 0.0f : minimum.m_flValue;
}

// src: guess - server.dll:0x0ca1e0 scales the base cast point by the caster's cast-time modifier.
float CDAC_Ability::GetEffectiveCastPoint()
{
    CDAC_NPC* caster = GetAbilityCaster(this);
    if (!caster)
        return GetAbilityCastPoint();

    float percentage = GetMinimumModifierValue(caster->m_pModifierManager, MODIFIER_PROPERTY_CASTTIME_PERCENTAGE);
    return GetAbilityCastPoint() * ((100.0f - percentage) * 0.01f);
}
