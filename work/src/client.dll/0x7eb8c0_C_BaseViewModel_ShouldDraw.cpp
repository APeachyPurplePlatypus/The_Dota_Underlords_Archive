// src: RTTI .?AVC_BaseViewModel@@ (slot 82); str "vm_draw_always", "r_drawviewmodel", "vr_hide_viewmodel"; public Source SDK
//      game/shared/baseviewmodel_shared.cpp / c_baseviewmodel.cpp C_BaseViewModel::ShouldDraw.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_prop_vr_hand.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar vm_draw_always;    // src: client.dll:0x1166fd0
extern ConVar r_drawviewmodel;   // src: client.dll:0x117cfd0
extern ConVar vr_hide_viewmodel; // src: client.dll:0x11761c0

enum { MAX_SPLITSCREEN_PLAYERS = 1 };                         // Source SDK const.h, as in 0x743810
extern C_BasePlayer* s_pLocalPlayer[MAX_SPLITSCREEN_PLAYERS]; // src: Source SDK name; client.dll:0x11622d8

static const uint32_t EF_NODRAW = 0x20;               // src: public SDK const.h
static const int kRenderNone = 10;                    // src: public SDK const.h
enum { OBS_MODE_NONE = 0, OBS_MODE_IN_EYE = 4 };      // guess: the shipped value 4 of the shareddefs.h list

static inline C_BasePlayer* ToBasePlayer(C_BaseEntity* pEntity)
{
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<C_BasePlayer*>(pEntity);
}

// client.dll:0x7eb8c0 (261 B)
bool C_BaseViewModel::ShouldDraw()
{
    if (IsEffectActive(EF_NODRAW))
        return false;
    if (m_nRenderMode == kRenderNone)
        return false;

    if (vm_draw_always.GetBool())
        return true;
    if (!r_drawviewmodel.GetBool())
        return false;
    if (g_pVRSystemB && g_pVRSystemB->IsActive() && vr_hide_viewmodel.GetBool())
        return false;

    C_BasePlayer* pLocalPlayer = s_pLocalPlayer[0];
    if (GetOwnerEntity() != pLocalPlayer)
        return false;

    C_BasePlayer* pOwner = ToBasePlayer(GetOwnerEntity());
    if (pOwner) {
        if (pOwner->OnInEyeObserverCheck())
            return false;
        if (pOwner->GetObserverMode() != OBS_MODE_NONE && pOwner->GetObserverMode() != OBS_MODE_IN_EYE)
            return false;
    }

    return C_BaseModelEntity::ShouldDraw();
}
