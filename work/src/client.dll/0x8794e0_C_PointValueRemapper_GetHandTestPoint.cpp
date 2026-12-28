// src: RTTI .?AVC_PointValueRemapper@@; called by 0x879600 and C_PointValueRemapper::UpdateRemapValue (client.dll:0x87a300)
#include "source2/client_point_value_remapper.h"
#include "source2/client_vr_hand_lookup.h"

// client.dll:0x8794e0 (280 B); guess: name
bool C_PointValueRemapper::GetHandTestPoint(C_BasePlayer* pPlayer, int nHand, Vector* pTestPoint) {
    C_PropVRHand* pHand = GetLiteralHand(static_cast<C_PropHMDAvatar*>(ClientSystemEntityFromHandle(pPlayer->m_hPropHMDAvatar)), nHand);
    *pTestPoint = pHand->GetUseOrigin();
    return pHand->IsInputHeld(1, 0);
}
