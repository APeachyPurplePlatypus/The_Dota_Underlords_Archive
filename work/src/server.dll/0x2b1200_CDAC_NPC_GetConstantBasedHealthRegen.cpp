// src: RTTI CDAC_NPC (server.dll vtable slot 220, shared by 4 classes; mac552 counterpart 0x56cf70 is slot 221 of
//      the CDAC_NPC typeinfo vtable). Sum of the MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT handlers (byte map entry
//      +0x86 = 0x40 + 70) called with the default parameter block (server.dll:0x11efc50).
// guess: name (Dota CDOTA_BaseNPC::GetConstantBasedHealthRegen shape; slot 216 is the recorded-name mana twin).
#include "include/dac_modifier_events.h"
#include "include/h6_dac_modifier_function_sums.h"

extern CModifierParams g_DefaultModifierParams; // src: server.dll:0x11efc50 (parameter block every parameterless property sum passes)

// The handler list of one modifierfunction, null when the function has none (inline form of 0x298f20 without the
// list creation: `lea rbx,[lists+i*24]; test rbx,rbx` at server.dll:0x2b1235).
// guess: name.
inline CUtlVector<ModifierFunctionHandler_t>* FindFunctionHandlers(CDAC_ModifierManager* pManager, int nFunction)
{
    uint8_t iList = pManager->m_iFunctionHandlerList[nFunction];
    if (iList == 0xff)
        return nullptr;
    return &pManager->m_vecFunctionHandlers[iList];
}

// Plain sum of the handlers' values, 0 when no modifier declares the function.
// guess: name; inline accessor expanded in its callers.
inline float GetModifierSum(CDAC_ModifierManager* pManager, int eFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(eFunction))
        return 0.0f;
    float fl = 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, eFunction);
    if (pHandlers) {
        ModifierFunctionHandler_t* pEnd = pHandlers->Base() + pHandlers->Count();
        for (ModifierFunctionHandler_t* pHandler = pHandlers->Base(); pHandler != pEnd; ++pHandler) {
            fl += (pHandler->m_pModifier->*pHandler->m_pfnHandler)(params).m_flValue;
        }
    }
    return fl;
}

// server.dll:0x2b1200 (159 B)
float CDAC_NPC::GetConstantBasedHealthRegen()
{
    return GetModifierSum(m_pModifierManager, MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT, g_DefaultModifierParams);
}
