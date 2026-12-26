// src: str "CCustomGameEventManager::Script_UnregisterListener - Invalid ID\n",
//      "CCustomGameEventManager::Script_UnregisterListener - ID %d not found.\n"
//      (server.dll:0x3eae10, 278 B, 3 chunks); RTTI .?AVCCustomGameEventManager@@.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstringmap.h"
#include "source2/vscript/script_scope.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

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

    virtual ~CCustomGameEventManager() = default;

    void Script_UnregisterListener(int nListenerID);

    const char* m_pszName;                                    // +0x08 (CAutoGameSystem base)
    int m_nNextListenerID;                                    // +0x10
    CUtlStringMap<CUtlVector<ScriptListener_t*>*> m_Listeners; // +0x18
};
static_assert(sizeof(CCustomGameEventManager::ScriptListener_t) == 0x10, "ScriptListener_t size");
static_assert(offsetof(CCustomGameEventManager, m_Listeners) == 0x18, "m_Listeners offset");

void CCustomGameEventManager::Script_UnregisterListener(int nListenerID) {
    if (nListenerID == -1) {
        Msg("CCustomGameEventManager::Script_UnregisterListener - Invalid ID\n");
        return;
    }

    for (uint32_t i = 0; i < static_cast<uint32_t>(m_Listeners.m_Vector.Count()); ++i) {
        CUtlVector<ScriptListener_t*>* pListeners = m_Listeners.m_Vector[static_cast<uint16_t>(i)];
        int nCount = pListeners->Count();
        for (int j = 0; j < nCount; ++j) {
            ScriptListener_t* pListener = (*pListeners)[j];
            if (pListener->m_nListenerID == nListenerID) {
                delete pListener;
                pListeners->Remove(j);
                return;
            }
        }
    }

    Msg("CCustomGameEventManager::Script_UnregisterListener - ID %d not found.\n", nListenerID);
}
