// src: RTTI CDAC_ProjectileManager (server.dll vtable 0xdf77a0).
// Sized operator delete is out of line at server.dll 0xb7f090.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

// src: guess - record and field names inferred from tracking projectile creation
// at 0x2ef230. The allocation and sized delete both use 0x50 bytes.
struct DACTrackingProjectile {
    int m_nID;
    float m_vPosition[3];
    int m_nSpeed;
    int m_nParticle;
    CEntityHandle m_hTarget;
    float m_vTargetPosition[3];
    const char* m_pszEffect;
    CEntityHandle m_hAbility;
    CEntityHandle m_hSource;
    bool m_bDodgeable;
    bool m_bAttack;
    bool m_bDodged;
    bool m_bProvidesVision;
    int m_nVisionRadius;
    int m_nVisionTeam;
    void* m_pExtraData;
};
static_assert(sizeof(DACTrackingProjectile) == 0x50, "tracking projectile");

// src: guess - linear projectile creation at 0x2ef980 initializes four
// vectors, radius interpolation, unit filters and the particle index.
// GameInit destroys the hit list embedded at +0x68 before sized delete.
struct DACLinearProjectile {
    float m_vOrigin[3];
    float m_vPosition[3];
    float m_vVelocity[3];
    float m_vDirection[3];
    float m_flRadius;
    float m_flRadiusChange;
    float m_flDistance;
    int m_nTargetTeam;
    int m_nTargetType;
    int m_nTargetFlags;
    int m_nID;
    int m_nParticle;
    unsigned char m_nFlags;
    int m_nVisionRadius;
    int m_nVisionTeam;
    float m_flExpireTime;
    CEntityHandle m_hSource;
    CUtlVector<CEntityHandle> m_vecUnitsHit;
    CEntityHandle m_hAbility;
    void* m_pExtraData;
};
static_assert(offsetof(DACLinearProjectile, m_vecUnitsHit) == 0x68, "hit list");
static_assert(sizeof(DACLinearProjectile) == 0x90, "linear projectile");

class CDAC_ProjectileManager : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override;

    void* m_pState; // guess: same prefix as the static manager in 0xc39ec0_StaticManagers_AtexitDtors.cpp
    CUtlVector<DACTrackingProjectile*> m_vecTracking;
    CUtlVector<DACLinearProjectile*> m_vecLinear;
    int m_nNextProjectileID;
};
static_assert(offsetof(CDAC_ProjectileManager, m_nNextProjectileID) == 0x48, "projectile ID");

// src: RTTI - slot 3 in the IGameSystem layout, server.dll 0x2ef0e0.
void CDAC_ProjectileManager::GameInit(const EventGameInit_t& msg) {
    m_vecTracking.PurgeAndDeleteElements();
    m_vecLinear.PurgeAndDeleteElements();
    m_nNextProjectileID = 0;
}
