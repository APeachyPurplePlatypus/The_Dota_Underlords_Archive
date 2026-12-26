// src: RTTI CFuncConveyor (vtable slot 114 = Use; datadesc entry for 0x7f6a10); schema m_flConveyorSpeed, CBaseEntity::m_flSpeed (+0x24c)
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w164_func_conveyor.h"

static inline float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x7f6980 (91 B): using the conveyor reverses it
void CFuncConveyor::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    m_flSpeed = -m_flSpeed;
    UpdateSpeed(m_flSpeed);
}

// server.dll:0x7f6a10 (99 B)
void CFuncConveyor::InputSetSpeed(const CEntityInputData& inputdata) {
    m_flSpeed = InputToFloat(inputdata);
    UpdateSpeed(m_flSpeed);
}
