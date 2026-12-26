// The private scripts of an entity
// src: server.dll:0xb19b90 (584 B); str "%s executing script: %s\n", "thisEntity"; public Source SDK 2013
//      game/server/baseentity.cpp CBaseEntity::RunVScripts, ValidateScriptScope
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_common.h"
#include "source2/entity_script_scope.h"
#include "source2/vscript_concmd_g13.h"

__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<char*, CUtlMemory<char*, int> >& outStrings); // src: imp:vstdlib.dll
const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0 (name as in server_env_tilt.h)
inline const char* GetDebugName(const CEntityInstance* pEntity) { return EntityIdentityGetDebugName(pEntity->m_pEntity); }
extern int LOG_VSCRIPT_CHANNEL;                                     // src: server.dll:0x125bac4

// public SDK tier1/utlvector.h: owns the strings that V_SplitString allocates
class CUtlStringList : public CUtlVector<char*, CUtlMemory<char*, int> > {
public:
    ~CUtlStringList() {
        for (int i = 0; i < Count(); i++)
            g_pMemAlloc->Free(Element(i));
    }
};

// The scope the private scripts of an entity run in, with the entity as "thisEntity". The member is not in the schema and
// entity_common.h names it m_pEntityComponentList. guess: name
inline HSCRIPT& PrivateScriptScope(CEntityInstance* pEntity) { return reinterpret_cast<HSCRIPT&>(pEntity->m_pEntityComponentList); }
inline HSCRIPT& ScriptInstance(CEntityIdentity* pIdentity) { return reinterpret_cast<HSCRIPT&>(pIdentity->m_nReserved28); }

inline void ValidatePrivateScriptScope(CEntityInstance* pEntity) {
    if (PrivateScriptScope(pEntity))
        return;
    PrivateScriptScope(pEntity) = g_pScriptVM->CreateScope(nullptr);
    if (PrivateScriptScope(pEntity)) {
        if (!ScriptInstance(pEntity->m_pEntity))
            ScriptInstance(pEntity->m_pEntity) = g_EntityScriptScope.CreateScriptInstance(pEntity, nullptr);
        g_pScriptVM->SetValue(PrivateScriptScope(pEntity), "thisEntity", CVariant(ScriptInstance(pEntity->m_pEntity)));
    }
}

// public Source SDK 2013 CBaseEntity::RunScriptFile
inline bool RunPrivateScriptFile(CEntityInstance* pEntity, const char* pszScriptFile) {
    ValidatePrivateScriptScope(pEntity);
    return g_EntityScriptScope.RunScriptFile(pszScriptFile, PrivateScriptScope(pEntity), true);
}

void CEntityInstance::RunVScripts() {
    if (!m_iszPrivateVScripts.m_pString)
        return;

    CUtlStringList scripts;
    V_SplitString(m_iszPrivateVScripts.m_pString, " ", scripts);
    for (int i = 0; i < scripts.Count(); i++) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_MESSAGE))
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_MESSAGE, "%s executing script: %s\n", GetDebugName(this), scripts[i]);
        RunPrivateScriptFile(this, scripts[i]);
    }
}
