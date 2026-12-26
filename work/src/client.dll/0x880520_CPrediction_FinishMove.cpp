// src: RTTI (.?AVCPrediction@@ in client.dll); client.dll:0x880520 (CPrediction::FinishMove, 236 B);
//      public Source SDK 2013 game/client/prediction.cpp CPrediction::FinishMove;
//      uses shared source2/client_entities.h (C_BasePlayer), source2/client_gamemovement.h (CMoveData),
//      source2/client_prediction.h (CPrediction), and include/w193_entity_lookup.h (GameEntityFromHandle).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "include/w193_entity_lookup.h"
#include "source2/client_gamemovement.h"
#include "source2/client_prediction.h"

struct CPredUserCmd;
class CPredPlayerFinish;

class IClientVehiclePred {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void FinishMove(CPredPlayerFinish* pPlayer, CPredUserCmd* pCmd, CMoveData* pMove); // slot 7 (+0x38)
};

class CVehicleEntityPred {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088();
    virtual IClientVehiclePred* GetClientVehicle(); // slot 89 (+0x2c8)
};

class CPredPlayerFinish : public C_BasePlayer {
public:
    void SetAbsVelocity(const Vector& vecVelocity); // src: client.dll:0x261b40
};
static_assert(offsetof(CPredPlayerFinish, m_pGameSceneNode) == 0x288, "m_pGameSceneNode");
static_assert(offsetof(CPredPlayerFinish, m_Local) + offsetof(C_PlayerLocalData, m_nOldButtons) == 0xcec, "m_Local.m_nOldButtons");
static_assert(offsetof(CPredPlayerFinish, m_flMaxspeed) == 0xf20, "m_flMaxspeed");
static_assert(offsetof(CPredPlayerFinish, m_hVehicle) == 0xf28, "m_hVehicle");

class CPredictionFinishOps : public CPrediction {
public:
    void FinishMove(CPredPlayerFinish* pPlayer, CPredUserCmd* pCmd, CMoveData* pMove); // src: client.dll:0x880520 (236 B)
};

// client.dll:0x880520 (236 B)
void CPredictionFinishOps::FinishMove(CPredPlayerFinish* pPlayer, CPredUserCmd* pCmd, CMoveData* pMove) {
    pPlayer->SetAbsVelocity(pMove->m_vecVelocity);
    pPlayer->m_Local.m_nOldButtons = static_cast<int32_t>(pMove->m_nButtons);
    if (pMove->m_flClientMaxSpeed != pPlayer->m_flMaxspeed) {
        pPlayer->m_flMaxspeed = pMove->m_flClientMaxSpeed;
    }
    reinterpret_cast<CPredSceneNode*>(pPlayer->m_pGameSceneNode)->SetAngles(&pMove->m_vecAbsOrigin);
    CVehicleEntityPred* pVehEnt = reinterpret_cast<CVehicleEntityPred*>(GameEntityFromHandle(pPlayer->m_hVehicle));
    if (pVehEnt) {
        IClientVehiclePred* pVehicle = pVehEnt->GetClientVehicle();
        if (pVehicle) {
            pVehicle->FinishMove(pPlayer, pCmd, pMove);
        }
    }
}
