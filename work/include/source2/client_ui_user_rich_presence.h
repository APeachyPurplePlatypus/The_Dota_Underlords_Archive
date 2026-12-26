#pragma once
// src: RTTI .?AVCDAC_UI_UserRichPresence@@ (vtable client.dll:0xd52950), factory with inlined constructor 0x239ef0 (0x28 bytes)
#include <stddef.h>
#include <stdint.h>

#include "client_dac_avatarimage.h"
#include "steamclientpublic.h"

class CDAC_UI_UserRichPresence : public CDAC_UI_UserControl {
public:
    bool OnFriendStatusChanged(CSteamID steamID, int nChangeFlags); // src: client.dll:0x23a380 event "DACFriendStatusChanged"; guess: the second name (not used)
};
static_assert(sizeof(CDAC_UI_UserRichPresence) == 0x28, "CDAC_UI_UserRichPresence size");
