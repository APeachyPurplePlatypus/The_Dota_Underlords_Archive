// game/client/c_props.cpp (C_DynamicProp input handlers).
// src: str "InputTurnOn", "InputTurnOff", "InputSetDefaultAnimation" (class data description client.dll:0x6e2360
//      stores the three handler addresses); Source SDK 2013 game/server/props.cpp CDynamicProp::InputTurnOn,
//      InputTurnOff, InputSetDefaultAnimation.
// client.dll:0x6e2130 InputSetDefaultAnimation (114 B), 0x6e22d0 InputTurnOn (45 B), 0x6e2300 InputTurnOff (67 B).
#include "source2/client_props.h"
#include "source2/entity_io.h"

#define EF_NODRAW 0x020 // public SDK const.h

// client.dll:0x6e2130
void C_DynamicProp::InputSetDefaultAnimation(inputdata_t& inputdata) {
    CUtlSymbolLarge iszAnim = AllocPooledString(InputValueString(inputdata.value));
    m_iszDefaultAnim = iszAnim;
}

// client.dll:0x6e22d0
void C_DynamicProp::InputTurnOn(inputdata_t& inputdata) {
    RemoveEffects(EF_NODRAW);
}

// client.dll:0x6e2300
void C_DynamicProp::InputTurnOff(inputdata_t& inputdata) {
    AddEffects(EF_NODRAW);
}
