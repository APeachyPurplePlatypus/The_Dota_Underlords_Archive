#pragma once
// The one body of the parent getter for the link groups whose members keep registers over its call.
#include "../server.dll/include/dac_modifier_events.h"

// server.dll:0x2a4660 (86 B leaf)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}
