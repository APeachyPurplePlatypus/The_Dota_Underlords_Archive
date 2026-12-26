// game/server/dac/dac_player.cpp
// src: RTTI (.?AVCDACPlayer@@, vtable server.dll:0xdf6588 slot 4; .?AVCBaseAnimatingController@@, vtable 0xee0e58 slot 26);
//      schema (work/schemas/server.dll.json: CDACPlayer 0x1510, CBaseAnimatingController::m_bClientSideAnimation +0xe4);
//      src: guess - slot 4 initializes the body scene node with this entity and enables client-side animation.
// Reconstructed Source 2 server CDACPlayer::OnPostCreate (server.dll:0x2eee30, 113 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"

// CGameSceneNode slot 3 (+0x18, server.dll:0x756e90) initializes owner/name; client_entities.h keeps placeholder v3().
class IGameSceneNodeInit {
public:
    virtual void Slot0();
    virtual ~IGameSceneNodeInit();
    virtual void Slot2();
    virtual void Init(const char* pszName, CEntityInstance* pOwner); // slot 3 (+0x18)
};

// server.dll:0x2eee30 (113 B, vtable slot 4)
void CDACPlayer::OnPostCreate() {
    CEntityInstance_OnPostCreate(this);
    reinterpret_cast<IGameSceneNodeInit*>(m_CBodyComponent->m_pSceneNode)->Init(nullptr, this);
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    CBaseAnimatingController* pController =
        pSkel ? reinterpret_cast<CBaseAnimatingController*>(pSkel->m_pAnimationController) : nullptr;
    pController->m_bClientSideAnimation = true;
}
