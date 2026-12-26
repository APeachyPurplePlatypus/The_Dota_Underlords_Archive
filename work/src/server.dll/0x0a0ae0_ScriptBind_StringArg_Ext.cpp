// src: FUN_000a0ae0 family: VScript binding wrappers taking a string argument, further argument shapes and return types (server.dll)
// Same template as 0x413310_ScriptBind_StringArg.cpp: argument count, null return and context checks, then the bound call.
// Void forms forward straight to the bound function; value-return forms build a CScriptVariant result, commit it to pReturn and
// make the returned vector-like types owned. Member-function-pointer form (ScriptIntValue_t return) goes through CScriptBoundObject.
#include "include/script_bind_string_args.h"

typedef void (*Fn_Str)(void*, const char*);
// src: FUN_000a0ae0 (server.dll:0xa0ae0)
bool FUN_000a0ae0(Fn_Str pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 1 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]));
        return true;
    }
    return false;
}
typedef ScriptIntValue_t (CScriptBoundObject::*Fn_Str_RIntVal)(const char*);
// src: FUN_000ae8c0 (server.dll:0xae8c0)
bool FUN_000ae8c0(Fn_Str_RIntVal pfn, CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = (pContext->*pfn)(pszArg0).m_nValue;
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef float (*Fn_Str_RF)(void*, const char*);
// src: FUN_000aea80 (server.dll:0xaea80)
bool FUN_000aea80(Fn_Str_RF pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_FLOAT;
        result.m_nFlags = 0;
        result.m_float = pfn(pContext, pszArg0);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef bool (*Fn_Str_Q_RB)(const char*, uint64_t);
// src: FUN_003c34a0 (server.dll:0x3c34a0), a free-function binding: requires a null context
bool FUN_003c34a0(Fn_Str_Q_RB pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pszArg0, ScriptArg_Raw(&pArgs[1]));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef const char* (*Fn_I_Str_RStr)(void*, int, const char*);
// src: FUN_003c3730 (server.dll:0x3c3730)
bool FUN_003c3730(Fn_I_Str_RStr pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result(pfn(pContext, pArgs[0].m_int, ScriptArg_AsString(&pArgs[1])));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef float (*Fn_Str_F_RF)(void*, const char*, float);
// src: FUN_00432620 (server.dll:0x432620)
bool FUN_00432620(Fn_Str_F_RF pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        float flArg1 = pArgs[1].AsFloat();
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_FLOAT;
        result.m_nFlags = 0;
        result.m_float = pfn(pContext, pszArg0, flArg1);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef void (*Fn_Str_I_F_F)(void*, const char*, int, float, float);
// src: FUN_004328c0 (server.dll:0x4328c0)
bool FUN_004328c0(Fn_Str_I_F_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 4 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), pArgs[1].AsInt(), pArgs[2].AsFloat(), pArgs[3].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Str_F)(void*, const char*, const char*, float);
// src: FUN_00432d30 (server.dll:0x432d30)
bool FUN_00432d30(Fn_Str_Str_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsString(&pArgs[1]), pArgs[2].AsFloat());
        return true;
    }
    return false;
}
typedef bool (*Fn_Str_RB)(void*, const char*);
// src: FUN_00432f80 (server.dll:0x432f80)
bool FUN_00432f80(Fn_Str_RB pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pContext, pszArg0);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef int (*Fn_Str_I_RI)(void*, const char*, int);
// src: FUN_00433090 (server.dll:0x433090)
bool FUN_00433090(Fn_Str_I_RI pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        int nArg1 = pArgs[1].AsInt();
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = pfn(pContext, pszArg0, nArg1);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef int (*Fn_Str_RI)(void*, const char*);
// src: FUN_00433ac0 (server.dll:0x433ac0)
bool FUN_00433ac0(Fn_Str_RI pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = pfn(pContext, pszArg0);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef ScriptHandle_t (*Fn_Str_RHandle)(void*, const char*);
// src: FUN_009349b0 (server.dll:0x9349b0)
bool FUN_009349b0(Fn_Str_RHandle pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        const char* pszArg0 = ScriptArg_AsString(&pArgs[0]);
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_HSCRIPT;
        result.m_nFlags = 0;
        result.m_pHandle = pfn(pContext, pszArg0).m_pHandle;
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef void (*Fn_Str_Str)(void*, const char*, const char*);
// src: FUN_00b17c90 (server.dll:0xb17c90)
bool FUN_00b17c90(Fn_Str_Str pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsString(&pArgs[1]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Str_Q)(void*, const char*, const char*, uint64_t);
// src: FUN_00b17da0 (server.dll:0xb17da0)
bool FUN_00b17da0(Fn_Str_Str_Q pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsString(&pArgs[1]), ScriptArg_Raw(&pArgs[2]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Q_Q_Var_F)(void*, const char*, uint64_t, uint64_t, const CScriptVariant*, float);
// src: FUN_00b17eb0 (server.dll:0xb17eb0)
bool FUN_00b17eb0(Fn_Str_Q_Q_Var_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 5 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_Raw(&pArgs[1]), ScriptArg_Raw(&pArgs[2]), &pArgs[3], pArgs[4].AsFloat());
        return true;
    }
    return false;
}
