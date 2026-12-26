#pragma once
// DACUnitRuntime::ReserveOwnCell, without the generated messages that dac_modifier_events.h includes
// (server_dac_combat_gesture.h has its own views of them). Define GAME_DLL before the first include.
// src: server.dll:0x2c3850 (twice), 0x2c6290 (expanded inline)
#include "source2/dac_unit_runtime.h"
#include "dac_unit_origin.h"

inline void DACUnitRuntime::ReserveOwnCell() { ReserveCellForUnit(m_pUnit, UnitOrigin(m_pUnit), -1.0f); }
