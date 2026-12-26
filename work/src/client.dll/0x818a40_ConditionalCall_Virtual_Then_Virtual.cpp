// client.dll:0x818a40: CGameClientExports (RTTI .?AVCGameClientExports@@), str "gameui_activated"
#include "source2/client_game_client_exports.h"
#include "source2/gameeventlistener.h"

void CGameClientExports::OnGameUIActivated() {
    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("gameui_activated");
    if (pEvent) {
        g_pGameEventManager2->FireEventClientSide(pEvent);
    }
}
