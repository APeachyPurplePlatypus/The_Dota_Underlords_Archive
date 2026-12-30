// src: RTTI CCustomGameEventManager, CAutoGameSystem slot 4. GameInit (0x3e9a10)
// registers the script instance "CustomGameEventManager" and the same handlers.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"
#include "source2/interfaces/igameeventsystem.h"
#include "source2/tier1/utlstringmap.h"
#include "source2/vscript/script_scope.h"

class CClientMsg_CustomGameEvent;
class CClientMsg_CustomGameEventBounce;
extern INetworkMessageInternal* g_pMsgCustomGameEvent;       // server.dll:0x12a96d8
extern INetworkMessageInternal* g_pMsgCustomGameEventBounce; // server.dll:0x12a96e0

class CCustomGameEventManager : public CAutoGameSystem {
public:
    void GameShutdown(const EventGameShutdown_t& msg) override;

    // src: guess - clientmessages.proto, second handler reads player_index at +0x28.
    bool OnCustomGameEvent(const CClientMsg_CustomGameEvent& event); // 0x3ea3b0
    bool OnCustomGameEventBounce(const CClientMsg_CustomGameEventBounce& event); // 0x3ea6c0

    // src: Script_UnregisterListener (0x3eae10), vector purge (0x411120).
    struct ScriptListener_t {
        ~ScriptListener_t() {
            if (m_hCallback) {
                g_pScriptVM->ReleaseFunction(m_hCallback);
                m_hCallback = nullptr;
            }
        }

        HSCRIPT m_hCallback; // +0x00
        int m_nListenerID;   // +0x08
    };

    struct ListenerList_t {
        ~ListenerList_t() { m_vecListeners.PurgeAndDeleteElements(); }
        CUtlVector<ScriptListener_t*> m_vecListeners;
    };
    int m_nNextListenerID;
    CUtlStringMap<ListenerList_t*> m_Listeners;
    int m_nEventCount; // src: guess - reset after clearing the listener map.
};
static_assert(offsetof(CCustomGameEventManager, m_nEventCount) == 0xb0, "shutdown counter");

void CCustomGameEventManager::GameShutdown(const EventGameShutdown_t& msg)
{
    if (!g_pScriptVM)
        return;

    CUtlDelegate<bool(const CClientMsg_CustomGameEvent&)> handler(this, &CCustomGameEventManager::OnCustomGameEvent);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(nullptr, handler.GetAbstractDelegate(), g_pMsgCustomGameEvent);
    CUtlDelegate<bool(const CClientMsg_CustomGameEventBounce&)> bounce(this, &CCustomGameEventManager::OnCustomGameEventBounce);
    g_pGameEventSystem->UnregisterGameEventHandlerAbstract(nullptr, bounce.GetAbstractDelegate(), g_pMsgCustomGameEventBounce);

    auto& listeners = m_Listeners;
    listeners.m_Vector.PurgeAndDeleteElements();
    listeners.m_SymbolTable.RemoveAll();
    m_nEventCount = 0;
}
