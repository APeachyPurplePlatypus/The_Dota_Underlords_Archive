// src: server.dll CFuncBrush (see the header); Source SDK 2013 game/server/modelentities.cpp. Area game.
#include "source2/server_func_brush_ent.h"

// server.dll:0x893780
void CFuncBrush::InputToggle(inputdata_t& inputdata) {
    if (IsOn())
        TurnOff();
    else
        TurnOn();
}
