// src: RTTI .?AVCDAC_UI_AvatarImage@@ (client.dll vtable 0xd1cb98, slot 26); str "lazy" @ 0xd23740
//   BSetProperty (0x1139c0, 193 B): the "lazy" layout property defers loading; anything else goes to CDAC_UI_UserControl.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_dac_avatarimage.h"

// client.dll:0x1139c0 (193 B)
bool CDAC_UI_AvatarImage::BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) {
    static const panorama::CPanoramaSymbol s_symLazy("lazy");
    if (symName == s_symLazy) {
        return panorama::FUN_b3bdc0(pchValue, &m_bDeferLoad);
    }
    return CDAC_UI_UserControl::BSetProperty(symName, pchValue);
}
