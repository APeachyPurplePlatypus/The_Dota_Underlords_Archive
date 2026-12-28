#pragma once
// The script scope of the entity library (server.dll:0x1253aa0) with its cached script functions.
// src: str "DispatchPrecache", "DispatchSpawn" (server.dll:0xb3d920, 0xb3dca0); public SDK DEFINE_SCRIPT_PROXY_* shape
#include <stddef.h>

#include "vscript/script_scope.h"

class CScriptNativeOutputs; // script class name in client.dll:0xa6cec0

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
    void UnregisterEntity(CEntityInstance* pEntity, HSCRIPT hInstance); // src: guess - server.dll:0xb3c630, client.dll:0xa6df20
    // guess: name. The class that the script function "GetClassNameOverride" gives for a class (written to the buffer), or the
    // class itself. src: server.dll:0xb3d440
    const char* ResolveScriptClassName(const char* pszClassName, char* pszBuffer, int nBufferSize);
    bool GetClassNameOverride(CVariant* pResult, const char* const& pszClassName); // expanded at client.dll:0xa6ebd9
    bool GetInputsForScriptClass(CVariant* pResult, const char* const& pszClassName); // expanded in client.dll:0xa6e550
    // The script function of this name makes the script object of an entity. src: server.dll:0xb3a6e0
    bool CreateEntity(HSCRIPT* pResult, const char* const& pszClassName, const HSCRIPT& hInstance);
    // The scripts answer whether they handled the call; false when there is no such script function or when it failed.
    // src: client.dll:0xa6c070, 0xa6c8c0, 0xa6c470 (server.dll:0xb3a8c0, 0xb3b110, 0xb3acc0) guess: the parameter names
    bool DispatchActivate(bool* pResult, const HSCRIPT& hEntity);
    bool DispatchUpdateOnRemove(bool* pResult, const HSCRIPT& hEntity);
    bool DispatchInput(bool* pResult, const char* const& pszInput, const HSCRIPT& hEntity, const HSCRIPT& hInputData);
    // The CScriptNativeOutputs object of a class, from the script function "GetNativeOutputsForClass".
    // src: server.dll:0xb3d220, client.dll:0xa6e990 guess: name
    CScriptNativeOutputs* GetNativeOutputs(const char* pszClassName);
    bool GetNativeOutputsForClass(CVariant* pResult, const char* const& pszClassName);
    HSCRIPT GetCachedFunction(HSCRIPT& hFunction, const char* pszFunction); // guess: name

    // src: server.dll:0xb3a610 (206 B)
    template <typename ARG_TYPE_1, typename ARG_TYPE_2>
    ScriptStatus_t Call(HSCRIPT hFunction, CVariant* pReturn, ARG_TYPE_1 arg1, ARG_TYPE_2 arg2);
    // src: client.dll:0xa6c470
    template <typename ARG_TYPE_1, typename ARG_TYPE_2, typename ARG_TYPE_3>
    ScriptStatus_t Call(HSCRIPT hFunction, CVariant* pReturn, ARG_TYPE_1 arg1, ARG_TYPE_2 arg2, ARG_TYPE_3 arg3) {
        CVariant args[3] = { CVariant(arg1), CVariant(arg2), CVariant(arg3) };
        return g_pScriptVM->ExecuteFunction(hFunction, args, 3, pReturn, m_hScope, true);
    }
    using CScriptScope::Call;

    uint8_t m_Opaque18[0x20];             // +0x18..+0x38 // RULE-EXCEPTION: filler-member, see CEntityScriptClassNames for the first ones
    HSCRIPT m_hScriptFunc_GetInputsForScriptClass; // +0x38
    HSCRIPT m_hScriptFunc_GetClassNameOverride; // +0x40
    HSCRIPT m_hScriptFunc_CreateEntity;     // +0x48
    HSCRIPT m_hScriptFunc_DispatchInput;    // +0x50
    uint8_t m_Opaque58[0x10];             // +0x58..+0x68 // RULE-EXCEPTION: filler-member, function handles not reached by the code here
    HSCRIPT m_hScriptFunc_DispatchPrecache; // +0x68
    HSCRIPT m_hScriptFunc_DispatchSpawn;    // +0x70
    HSCRIPT m_hScriptFunc_DispatchActivate; // +0x78
    HSCRIPT m_hScriptFunc_DispatchUpdateOnRemove; // +0x80
    HSCRIPT m_hScriptFunc_GetNativeOutputsForClass; // +0x88
};
static_assert(offsetof(CEntityScriptScope, m_hScriptFunc_DispatchPrecache) == 0x68, "DispatchPrecache");
static_assert(offsetof(CEntityScriptScope, m_hScriptFunc_DispatchSpawn) == 0x70, "DispatchSpawn");
static_assert(offsetof(CEntityScriptScope, m_hScriptFunc_GetNativeOutputsForClass) == 0x88, "GetNativeOutputsForClass");

extern CEntityScriptScope g_EntityScriptScope; // src: server.dll:0x1253aa0 guess: name

class CScriptComponent;
// src: guess - removal flag, server.dll:0x12537f7 and client.dll:0x111b1e7.
extern bool g_bUpdateOnRemoveCalled;
// src: guess - server.dll:0xb3dde0 and client.dll:0xa6f550, dispatches through the component's script object.
extern void CScriptComponent_UpdateOnRemove(CScriptComponent* pComponent, CEntityInstance* pEntity);
