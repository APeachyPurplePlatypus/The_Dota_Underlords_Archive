// src: public SDK game/shared/baseplayer_shared.cpp CBasePlayer::GetFlashlightOffset; str "r_flashlightoffsetright",
//      "r_flashlightoffsetup", "r_flashlightoffsetforward"; vtable client.dll:0xe60fb0 slot 337
#include "../../include/source2/client_gamemovement.h"

extern ConVar r_flashlightoffsetx; // src: client.dll:0x11711d0 "r_flashlightoffsetright" (public SDK name)
extern ConVar r_flashlightoffsety; // src: client.dll:0x1171260 "r_flashlightoffsetup" (public SDK name)
extern ConVar r_flashlightoffsetz; // src: client.dll:0x11712f0 "r_flashlightoffsetforward" (public SDK name)

// client.dll:0x848390 (162 B)
void C_BasePlayer::GetFlashlightOffset(const Vector& vecForward, const Vector& vecRight, const Vector& vecUp, Vector* pVecOffset) const {
    *pVecOffset = r_flashlightoffsety.GetFloat() * vecUp + r_flashlightoffsetx.GetFloat() * vecRight + r_flashlightoffsetz.GetFloat() * vecForward;
}
