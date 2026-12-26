// src: public Source SDK game/shared/gamemovement.cpp CGameMovement::CheckStuck;
//      str "%s stuck on object %i/%s\n", "server"; imp:tier0.dll!Plat_FloatTime;
//      RTTI .?AVCGameMovement@@ (vtable slot 54); server.dll:0x857910 (722 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/server_gamemovement.h"
#include "source2/client_move_helper.h"
#include "source2/interfaces/ivengineserver2.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime
extern ConVar sv_showstuck;                               // src: server.dll:0x12789a0
extern void CreateStuckTable();                           // src: server.dll:0x857620
extern Vector rgv3tStuckTable[54];                        // src: server.dll:0x11d02d0

// server.dll:0x857910 (722 B)
int CGameMovement::CheckStuck(void)
{
    Vector base;
    Vector test;
    CBaseHandle hitent;
    int idx;
    float fTime;
    int i;
    trace_t traceresult;

    CreateStuckTable();

    {
        CEntityIndex nPlayerIdx = player->GetEntityIndex();

        m_bInStuckTest = true;
        hitent = TestPlayerPosition(mv->GetAbsOrigin(), COLLISION_GROUP_PLAYER_MOVEMENT, traceresult);
        m_bInStuckTest = false;
        if (hitent.m_Index == 0xFFFFFFFFu)
        {
            player->m_StuckLast = 0;
            return 0;
        }

        fTime = Plat_FloatTime();

        if (sv_showstuck.GetInt())
        {
            engine->Con_NPrintf(
                1,
                "%s stuck on object %i/%s\n",
                "server",
                !hitent.IsValid() ? 0x7FFF : static_cast<int>(hitent.m_Index & 0x7FFFu),
                MoveHelper()->GetName(hitent));
        }

        VectorCopy(mv->GetAbsOrigin(), base);

        if (m_flStuckCheckTime[nPlayerIdx.Get()][0] >= fTime - 0.05)
            return 1;

        m_flStuckCheckTime[nPlayerIdx.Get()][0] = fTime;
        MoveHelper()->AddToTouched(&traceresult, &mv->m_vecVelocity);
    }

    m_bInStuckTest = true;
    for (i = 0; i < 27; i++)
    {
        idx = (player->m_StuckLast++) % 54;
        VectorAdd(base, rgv3tStuckTable[idx], test);
        if (TestPlayerPosition(test, COLLISION_GROUP_PLAYER_MOVEMENT, traceresult).m_Index == 0xFFFFFFFFu)
        {
            m_bInStuckTest = false;
            player->m_StuckLast = 0;
            mv->SetAbsOrigin(test);
            return 0;
        }
    }
    m_bInStuckTest = false;

    return 1;
}
