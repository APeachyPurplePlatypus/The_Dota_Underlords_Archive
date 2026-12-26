// src: RTTI CDAC_Modifier_Assassin_Leap (vtable slot 93; five other leap classes inherit the body); str "modifier_untargettable",
//      "duration"
#include "include/ut2_dac_modifier_leap.h"
#include "include/dac_modifier_handles.h"
#include "source2/entity_handle_parts.h"

// src: server.dll:0x2a5700 (ecx = modifierfunction, rdx = parameters): calls every handler of the event. guess: name
void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params);

// server.dll:0xd0450 (723 B): announces the landing; the unit cannot be targeted for one moment
void CDAC_Modifier_Assassin_Leap::OnLeapFinished()
{
    CModifierParams params;
    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hunit), GetModifierParent(this));
    DispatchModifierEvent(MODIFIER_EVENT_ON_ASSASSIN_LANDED, params);

    KeyValues kv("modifier_untargettable");
    kv.SetFloat("duration", 0.001f);
    GetParentUnit(this)->AddNewModifier(GetParentUnit(this), nullptr, "modifier_untargettable", &kv, true);
}
