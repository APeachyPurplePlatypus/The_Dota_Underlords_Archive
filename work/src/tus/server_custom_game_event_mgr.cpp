// src: RTTI .?AVCCustomGameEventManager@@ (server.dll vtable 0xe36f90, slot 3 GameInit @ 0x3e9a10);
//      str "CustomGameEventManager" @ 0xe2e810; protos CM_CustomGameEvent (280) & CM_CustomGameEventBounce (281).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/interfaces/igameeventsystem.h"
#include "source2/vscript/ivscript.h"
#include "source2/vscript/script_scope.h"

struct CMsgCustomGameEvent;
struct CMsgCustomGameEventBounce;

extern INetworkMessageInternal* g_pCustomGameEvent;       // src: server.dll:0x12a96d8 (CM_CustomGameEvent, 280)
extern INetworkMessageInternal* g_pCustomGameEventBounce; // src: server.dll:0x12a96e0 (CM_CustomGameEventBounce, 281)

class CCustomGameEventManager : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override; // slot 3, server.dll:0x3e9a10 (268 B)

    bool OnCustomGameEvent(const CMsgCustomGameEvent& msg);             // src: server.dll:0x3ea3b0
    bool OnCustomGameEventBounce(const CMsgCustomGameEventBounce& msg); // src: server.dll:0x3ea6c0
};

// src: public Source 2 SDK vscript_utils / ScriptRegisterInstance pattern (RegisterInstance + SetValue)
static inline void ScriptRegisterInstance(IScriptVM* pVM, CCustomGameEventManager* pInst, const char* pszName) {
    HSCRIPT hScript = pVM->RegisterInstance(GetScriptDesc<CCustomGameEventManager>(), pInst);
    pVM->SetValue(nullptr, pszName, CVariant(hScript));
}

// server.dll:0x3e9a10 (268 B, 4 chained chunks)
void CCustomGameEventManager::GameInit(const EventGameInit_t& msg) {
    (void)msg;
    IScriptVM* pVM = g_pScriptVM;
    if (pVM != nullptr) {
        ScriptRegisterInstance(pVM, this, "CustomGameEventManager");
        g_pGameEventSystem->RegisterGameEventHandlerAbstract(
            nullptr,
            CUtlDelegate<bool(const CMsgCustomGameEvent&)>(this, &CCustomGameEventManager::OnCustomGameEvent).GetAbstractDelegate(),
            g_pCustomGameEvent,
            0);
        g_pGameEventSystem->RegisterGameEventHandlerAbstract(
            nullptr,
            CUtlDelegate<bool(const CMsgCustomGameEventBounce&)>(this, &CCustomGameEventManager::OnCustomGameEventBounce).GetAbstractDelegate(),
            g_pCustomGameEventBounce,
            0);
    }
}
