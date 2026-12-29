// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 77);
//      str "keybind_changed" (client.dll:0xe44ec0);
//      client.dll:0x81e4b0 (421 B, 3 chunks: 0x81e4b0 + 0x81e4b4 + 0x81e63b);
//      guess: name - OnKeyBindingChanged (notifies CKeyBindingListenerMgr and fires "keybind_changed" game event).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_entities.h"
#include "source2/client_key_binding_listener_mgr.h"
#include "source2/gameeventmanager.h"

extern IGameEventManager2* gameeventmanager; // src: client.dll:0x118d6a0

// client.dll:0x81e4b0 (421 B, CSource2Client slot 77)
void CSource2Client::OnKeyBindingChanged(ButtonCode_t buttonCode, const char* pchKeyName, const char* pchNewBinding)
{
    g_KeyBindingListenerMgr.OnKeyBindingChanged(buttonCode, pchKeyName, pchNewBinding);

    IGameEvent* pEvent = gameeventmanager->CreateEvent("keybind_changed");
    if (pEvent) {
        gameeventmanager->FireEventClientSide(pEvent);
    }
}
