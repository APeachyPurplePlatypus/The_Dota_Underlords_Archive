// src: RTTI .?AVCCustomGameEventManager@@; called from CCustomGameEventManager shutdown
//      (server.dll:0x3e9b94) on m_Listeners.m_Vector (+0x18).
//      server.dll:0x411120 (406 B, 5 chunks): CUtlVector<ListenerList_t*>::PurgeAndDeleteElements.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/vscript/script_scope.h"

class CCustomGameEventManager {
public:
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
};
static_assert(sizeof(CCustomGameEventManager::ScriptListener_t) == 0x10, "ScriptListener_t size");
static_assert(sizeof(CCustomGameEventManager::ListenerList_t) == 0x18, "ListenerList_t size");

template void CUtlVector<CCustomGameEventManager::ListenerList_t*>::PurgeAndDeleteElements();
