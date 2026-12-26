// src: FUN_00432200 family: VScript binding wrappers for argument-less bound calls that return a value (server.dll)
// Same template as 0x432160_ScriptBind_NumericArgs.cpp: argument count, return and context checks, call the bound
// function, build a CScriptVariant result, commit it to pReturn and make vector-like results owned.
// Compiler: MSVC 14.29.30037, --profile valve, /d2OptimizeMagicStatics- (area recipe).
#include "include/script_bind_string_args.h"

typedef uint64_t (*Fn_RU64)(void*);
// src: FUN_00432200 (server.dll:0x432200)
bool FUN_00432200(Fn_RU64 pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_UINT64;
        result.m_nFlags = 0;
        result.m_uint64 = pfn(pContext);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

typedef uint32_t (*Fn_RU32)(void*);
// src: FUN_004322f0 (server.dll:0x4322f0)
bool FUN_004322f0(Fn_RU32 pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_UINT32;
        result.m_nFlags = 0;
        result.m_uint = pfn(pContext);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

typedef const QAngle* (*Fn_RQAnglePtr)(void*);
// src: FUN_00433420 (server.dll:0x433420)
bool FUN_00433420(Fn_RQAnglePtr pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result(pfn(pContext));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

typedef const char* (*Fn_RStr)(void*);
// src: FUN_00433650 (server.dll:0x433650)
bool FUN_00433650(Fn_RStr pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result(pfn(pContext));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
