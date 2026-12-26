// client.dll:0x818a80: CGameClientExports (RTTI .?AVCGameClientExports@@), str "gameui_hidden"
#include "source2/client_game_client_exports.h"
#include "source2/gameeventlistener.h"

void CGameClientExports::OnGameUIHidden() {
    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("gameui_hidden");
    if (pEvent) {
        g_pGameEventManager2->FireEventClientSide(pEvent);
    }
}
