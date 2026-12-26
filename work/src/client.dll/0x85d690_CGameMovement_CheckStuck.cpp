// src: public Source SDK game/shared/gamemovement.cpp CGameMovement::CheckStuck;
//      str "%s stuck on object %i/%s\n", "client"; imp:tier0.dll!Plat_FloatTime;
//      RTTI .?AVCGameMovement@@ (vtable slot 54); client.dll:0x85d690 (990 B, 3-chunk CHAININFO).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_gamemovement.h"
#include "source2/client_move_helper.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime
extern ConVar cl_predict;                                 // src: client.dll:0x11727d8
extern ConVar sv_showstuck;                               // src: client.dll:0x1163338
extern void CreateStuckTable();                           // src: client.dll:0x85d3a0
extern Vector rgv3tStuckTable[54];                        // src: client.dll:0x10be210

// client.dll:0x85d690 (990 B, 3 chunks)
int CGameMovement::CheckStuck(void)
{
    if (!cl_predict.GetInt())
        return 0;

    Vector base;
    Vector test;
    CBaseHandle hitent;
    int idx;
    float fTime;
    int i;
    trace_t traceresult;

    CreateStuckTable();

    {
        EntIndex_t nPlayerIdx = player->GetEntityIndex();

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
            g_pMoveHelperEngine->Con_NPrintf(
                0,
                "%s stuck on object %i/%s\n",
                "client",
                !hitent.IsValid() ? 0x7FFF : static_cast<int>(hitent.m_Index & 0x7FFFu),
                MoveHelper()->GetName(hitent));
        }

        VectorCopy(mv->GetAbsOrigin(), base);

        if (MoveHelper()->IsWorldEntity(hitent))
        {
            player->m_StuckLast = 0;
            for (i = 0; i < 54; i++)
            {
                idx = (player->m_StuckLast++) % 54;
                VectorAdd(base, rgv3tStuckTable[idx], test);
                if (TestPlayerPosition(test, COLLISION_GROUP_PLAYER_MOVEMENT, traceresult).m_Index == 0xFFFFFFFFu)
                {
                    player->m_StuckLast = 0;
                    mv->SetAbsOrigin(test);
                    return 0;
                }
            }
        }

        if (m_flStuckCheckTime[nPlayerIdx.m_nValue][1] >= fTime - 0.05)
            return 1;

        IMoveHelper* pMoveHelper = MoveHelper();
        m_flStuckCheckTime[nPlayerIdx.m_nValue][1] = fTime;
        pMoveHelper->AddToTouched(&traceresult, &mv->m_vecVelocity);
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
