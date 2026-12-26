#pragma once
// src: RTTI .?AVCDAC_UI_Popup_JullIntro@@ (vtable client.dll:0xd3b888, set by the constructor chain at
//      0x1c4380 that also registers the handler below; str "PopupJullIntro")
// Patch-intro popup: opens the patch notes page named by the dac_popup_patch_intro_url ConVar.
// Handler name unknown: FUN_<rva>.
#include "../../../include/source2/tier1/convar.h"

extern "C" __declspec(dllimport) void ThreadShellExecuteEx(const char* pszOp, const char* pszFile, const char* pszParams, const char* pszDir); // src: imp:tier0.dll!ThreadShellExecuteEx

class CDAC_UI_Popup_JullIntro {
public:
    virtual ~CDAC_UI_Popup_JullIntro();

    bool FUN_001c1e80(); // src: str "open" (opens dac_popup_patch_intro_url)
};

extern ConVar dac_popup_patch_intro_url; // src: str "dac_popup_patch_intro_url" (client.dll:0x114b330, dynamic initializer 0x017b50)
