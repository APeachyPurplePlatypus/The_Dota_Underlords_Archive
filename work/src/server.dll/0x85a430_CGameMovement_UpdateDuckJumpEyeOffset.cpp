// src: RTTI .?AVCDCGGameMovement@@ (vtable server.dll:0xe0a2b0 slot 70); body = public Source SDK 2013
//      game/shared/gamemovement.cpp CGameMovement::UpdateDuckJumpEyeOffset.
#include "../../include/source2/server_gamemovement.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_nDuckJumpTimeMsecs)

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }

// src: public SDK gamemovement.h CGameMovement::FractionUnDucked
inline float FractionUnDucked(int msecs)
{
    return fpmin(fpmax((float)msecs / (float)TIME_TO_UNDUCK_MSECS, 0.0f), 1.0f);
}

// server.dll:0x85a430 (188 B)
void CGameMovement::UpdateDuckJumpEyeOffset()
{
    if (player->m_Local.m_nDuckJumpTimeMsecs != 0)
    {
        int nDuckMilliseconds = MAX(0, GAMEMOVEMENT_DUCK_TIME - (int)player->m_Local.m_nDuckJumpTimeMsecs);
        if (nDuckMilliseconds > TIME_TO_UNDUCK_MSECS)
        {
            SetNetworkVar<CPlayerLocalData_NetworkVar_m_nDuckJumpTimeMsecs>(player->m_Local.m_nDuckJumpTimeMsecs, 0u);
            SetDuckedEyeOffset(0.0f);
        }
        else
        {
            float flDuckFraction = SimpleSpline(1.0f - FractionUnDucked(nDuckMilliseconds));
            SetDuckedEyeOffset(flDuckFraction);
        }
    }
}
