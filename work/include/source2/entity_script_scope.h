#pragma once
// The script scope of the entity library (server.dll:0x1253aa0) with its cached script functions.
// src: str "DispatchPrecache", "DispatchSpawn" (server.dll:0xb3d920, 0xb3dca0); public SDK DEFINE_SCRIPT_PROXY_* shape
#include <stddef.h>

#include "vscript/script_scope.h"

// guess: name
class CEntityScriptScope : public CScriptScope {
public:
    // guess: the parameters are the script instance of the entity and the argument object
    void DispatchPrecache(HSCRIPT hInstance, HSCRIPT hArgument);
    void DispatchSpawn(HSCRIPT hInstance, HSCRIPT hArgument);
    // Runs a script file in a scope; false after an error. src: server.dll:0xb3da80
    bool RunScriptFile(const char* pszScriptName, HSCRIPT hScope, bool bWarnMissing);
    // The script instance of an entity. With a script class the "CreateEntity" function of the scripts makes it, and the entity
    // gets a script component. src: server.dll:0xb3c4b0 guess: name
    HSCRIPT CreateScriptInstance(CEntityInstance* pEntity, const char* pszClassName);
    // guess: name. The class that the script function "GetClassNameOverride" gives for a class (written to the buffer), or the
    // class itself. src: server.dll:0xb3d440
    const char* ResolveScriptClassName(const char* pszClassName, char* pszBuffer, int nBufferSize);
    // The script function of this name makes the script object of an entity. src: server.dll:0xb3a6e0
    bool CreateEntity(HSCRIPT* pResult, const char* const& pszClassName, const HSCRIPT& hInstance);
    HSCRIPT GetCachedFunction(HSCRIPT& hFunction, const char* pszFunction); // guess: name

    // src: server.dll:0xb3a610 (206 B)
    template <typename ARG_TYPE_1, typename ARG_TYPE_2>
    ScriptStatus_t Call(HSCRIPT hFunction, CVariant* pReturn, ARG_TYPE_1 arg1, ARG_TYPE_2 arg2);

    uint8_t m_Opaque18[0x30];             // +0x18..+0x48 // RULE-EXCEPTION: filler-member, see CEntityScriptClassNames for the first ones
    HSCRIPT m_hScriptFunc_CreateEntity;     // +0x48
    uint8_t m_Opaque50[0x18];             // +0x50..+0x68 // RULE-EXCEPTION: filler-member, function handles not reached by the code here
    HSCRIPT m_hScriptFunc_DispatchPrecache; // +0x68
    HSCRIPT m_hScriptFunc_DispatchSpawn;    // +0x70
};
static_assert(offsetof(CEntityScriptScope, m_hScriptFunc_DispatchPrecache) == 0x68, "DispatchPrecache");
static_assert(offsetof(CEntityScriptScope, m_hScriptFunc_DispatchSpawn) == 0x70, "DispatchSpawn");

extern CEntityScriptScope g_EntityScriptScope; // src: server.dll:0x1253aa0 guess: name
