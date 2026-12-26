// src: str "Script failed to find output \"%s\"\n", "CallScriptFunction"; public Source 2 SDK entity2/entityio.h;
//      server.dll:0xb182f0, 0xb19fe0 / client.dll:0xa673f0, 0xa690e0

// the module calls its out-of-line operator new here (server.dll:0x993470)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "source2/vscript/script_scope.h"

extern int LOG_VSCRIPT_CHANNEL; // src: server.dll:0x125bac4

ScriptClassDesc_t* GetScriptDesc(CEntityInstance*); // src: server.dll:0xb15d60

// guess: name; the methods belong to CEntityIdentity
class CEntityIdentityOutputs : public CEntityIdentity {
public:
    void FindOutputs(const char* pszOutputName, CUtlVector<CEntityIOOutput*>* pOutputs); // src: server.dll:0xb153d0
};

// guess: name; the method belongs to CEntityInstance
class CEntityInstanceScriptOutputs : public CEntityInstance {
public:
    void ConnectOutputToScript(const char* pszOutputName, const char* pszFunction, HSCRIPT hScope);
    // the script function "FireOutput" (bound in GetScriptDesc, server.dll:0xb15f83)
    void ScriptFireOutput(const char* pszOutputName, HSCRIPT hActivator, HSCRIPT hCaller, const CVariant& value, float flDelay);
};

void CEntityInstanceScriptOutputs::ConnectOutputToScript(const char* pszOutputName, const char* pszFunction, HSCRIPT hScope) {
    CUtlVector<CEntityIOOutput*> outputs;
    static_cast<CEntityIdentityOutputs*>(m_pEntity)->FindOutputs(pszOutputName, &outputs);
    if (outputs.Count() == 0) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_MESSAGE)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_MESSAGE, "Script failed to find output \"%s\"\n", pszOutputName);
        }
        return;
    }

    CEntityIOOutput* pOutput = outputs[0];
    EntityIOConnectionDesc_t desc(ENTITY_IO_TARGET_INVALID, nullptr, "CallScriptFunction", pszFunction, -1, 0.0f);
    if (hScope) {
        CEntityInstance* pScope = static_cast<CEntityInstance*>(
            g_pScriptVM->GetInstanceValue(hScope, GetScriptDesc(static_cast<CEntityInstance*>(nullptr))));
        SetHandlePartsFromEntity(desc.m_hTarget, pScope);
    }

    EntityIOConnection_t* pConnection = new EntityIOConnection_t;
    memcpy(static_cast<EntityIOConnectionDesc_t*>(pConnection), &desc, sizeof(desc));
    pConnection->m_bMarkedForRemoval = false;
    pConnection->m_pNext = pOutput->m_pConnections;
    pOutput->m_pConnections = pConnection;
}

// src: public Source SDK 2013 game/server/baseentity.h ToEnt
static CEntityInstance* ToEnt(HSCRIPT hScript) {
    if (!hScript) {
        return nullptr;
    }
    return static_cast<CEntityInstance*>(g_pScriptVM->GetInstanceValue(hScript, GetScriptDesc(static_cast<CEntityInstance*>(nullptr))));
}

void CEntityInstanceScriptOutputs::ScriptFireOutput(const char* pszOutputName, HSCRIPT hActivator, HSCRIPT hCaller, const CVariant& value,
                                                    float flDelay) {
    CEntityInstance* pActivator = ToEnt(hActivator);
    CEntityInstance* pCaller = ToEnt(hCaller);
    if (!pActivator) {
        pActivator = this;
    }
    if (!pCaller) {
        pCaller = this;
    }

    CUtlVector<CEntityIOOutput*> outputs;
    static_cast<CEntityIdentityOutputs*>(m_pEntity)->FindOutputs(pszOutputName, &outputs);
    int nOutputs = outputs.Count();
    for (int i = 0; i < nOutputs; i++) {
        outputs[i]->FireOutputInternal(pActivator, pCaller, &value, flDelay);
    }
}
