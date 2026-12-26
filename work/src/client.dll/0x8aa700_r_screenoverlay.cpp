// src: str "r_screenoverlay" (ConCommand registration), "off", "r_screenoverlay: %s\n"; public Source SDK 2013
//      game/client/viewrender.cpp r_screenoverlay.
#include "../../include/source2/client_command_args.h"
#include "../../include/source2/client_viewrender.h"
#include "../../include/source2/interfaces/imaterialsystem2.h"
#include "../../include/source2/interfaces/iresourcesystem.h"
#include "../../include/source2/resource_strong_handle.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

typedef CWeakHandle<InfoForResourceTypeIMaterial2> HMaterialWeak;
typedef CStrongHandle<InfoForResourceTypeIMaterial2> HMaterialStrong;

// client.dll:0x8aa700 (490 B); src: str "r_screenoverlay" (the console command it is registered for); guess: function name
void r_screenoverlay(const CCommandContext& context, const CCommand& args)
{
    if (args.ArgC() == 2) {
        if (!V_stricmp_fast("off", args[1])) {
            view->SetScreenOverlayMaterial(HMaterialWeak());
        } else {
            HMaterialStrong hMaterial(g_pMaterialSystem2->FindOrCreateMaterialFromResource(args[1]));
            if (hMaterial.m_pBinding && !(hMaterial.m_pBinding->m_nFlags & RESOURCE_BINDING_ERROR))
                view->SetScreenOverlayMaterial(HMaterialWeak(hMaterial.m_pBinding));
            else
                view->SetScreenOverlayMaterial(HMaterialWeak());
        }
    } else {
        HMaterialWeak hMaterial = view->GetScreenOverlayMaterial();
        char szName[256];
        g_pResourceSystem->GetResourceName(hMaterial.m_pBinding, szName, sizeof(szName));
        Warning("r_screenoverlay: %s\n", hMaterial.m_pBinding ? szName : "off");
    }
}
