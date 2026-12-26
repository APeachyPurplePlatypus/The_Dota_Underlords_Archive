// src: data description of CFuncRotating (server.dll:0x7f6f40) binds this handler to the input "StopAtStartPos";
//      Source SDK 2013 game/server/bmodels.cpp CFuncRotating::InputStopAtStartPos. This build passes m_flMaxSpeed
//      where the SDK text passes 0 (`movss xmm1, [rcx+0x654]` at 0x7f9746).
#include "../../include/source2/server_func_rotating.h"

// server.dll:0x7f9740 (105 B)
void CFuncRotating::InputStopAtStartPos(inputdata_t& inputdata)
{
    m_bStopAtStartPos = true;
    SetTargetSpeed(m_flMaxSpeed);
    SetMoveDoneTime(GetNextMoveInterval());
}
