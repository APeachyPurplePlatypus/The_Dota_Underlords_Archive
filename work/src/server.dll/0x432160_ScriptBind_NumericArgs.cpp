// src: FUN_00432160 family: VScript binding wrappers for numeric and vector arguments (server.dll)
// Same template as 0x413310_ScriptBind_StringArg.cpp: argument count, null return and context checks, then the bound call.
// Value-return forms build a CScriptVariant result, commit it to pReturn and make vector-like results owned.
#include "include/script_bind_string_args.h"

typedef void (*Fn_I_I)(void*, int32_t, int32_t);
// src: FUN_00432160 (server.dll:0x432160)
bool FUN_00432160(Fn_I_I pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsInt(), pArgs[1].AsInt());
        return true;
    }
    return false;
}
typedef void (*Fn_I_I_I)(void*, int32_t, int32_t, int32_t);
// src: FUN_00432490 (server.dll:0x432490)
bool FUN_00432490(Fn_I_I_I pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsInt(), pArgs[1].AsInt(), pArgs[2].AsInt());
        return true;
    }
    return false;
}
typedef ScriptHandle_t (*Fn_I_RHandle)(void*, int32_t);
// src: FUN_00432560 (server.dll:0x432560)
bool FUN_00432560(Fn_I_RHandle pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        int32_t nArg0 = pArgs[0].AsInt();
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_HSCRIPT;
        result.m_nFlags = 0;
        result.m_pHandle = pfn(pContext, nArg0).m_pHandle;
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef void (*Fn_F_F)(void*, float, float);
// src: FUN_004329f0 (server.dll:0x4329f0)
bool FUN_004329f0(Fn_F_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsFloat(), pArgs[1].AsFloat());
        return true;
    }
    return false;
}
typedef int (*Fn_Q_RI)(void*, uint64_t);
// src: FUN_00432a60 (server.dll:0x432a60)
bool FUN_00432a60(Fn_Q_RI pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = pfn(pContext, ScriptArg_Raw(&pArgs[0]));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef const Vector* (*Fn_Vec_RVecPtr)(void*, const Vector&);
// src: FUN_00433370 (server.dll:0x433370)
bool FUN_00433370(Fn_Vec_RVecPtr pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result(pfn(pContext, pArgs[0].AsVector()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef void (*Fn_F_F_F)(void*, float, float, float);
// src: FUN_004334b0 (server.dll:0x4334b0)
bool FUN_004334b0(Fn_F_F_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsFloat(), pArgs[1].AsFloat(), pArgs[2].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec)(void*, Vector);
// src: FUN_00433540 (server.dll:0x433540)
bool FUN_00433540(Fn_Vec pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 1 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector());
        return true;
    }
    return false;
}
typedef Vector (CScriptBoundObject::*Fn_I_I_RVec)(int32_t, int32_t);
// src: FUN_004336e0 (server.dll:0x4336e0)
bool FUN_004336e0(Fn_I_I_RVec pfn, CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result((pContext->*pfn)(pArgs[0].AsInt(), pArgs[1].AsInt()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef const Vector* (*Fn_I_RVecPtr)(void*, int32_t);
// src: FUN_00433a00 (server.dll:0x433a00)
bool FUN_00433a00(Fn_I_RVecPtr pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result(pfn(pContext, pArgs[0].AsInt()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef void (*Fn_B_F_F_I_F)(void*, bool, float, float, int32_t, float);
// src: FUN_0043ed30 (server.dll:0x43ed30)
bool FUN_0043ed30(Fn_B_F_F_I_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 5 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsBool(), pArgs[1].AsFloat(), pArgs[2].AsFloat(), pArgs[3].AsInt(), pArgs[4].AsFloat());
        return true;
    }
    return false;
}
typedef Vector (CScriptBoundObject::*Fn_I_RVec)(int32_t);
// src: FUN_00444ff0 (server.dll:0x444ff0)
bool FUN_00444ff0(Fn_I_RVec pfn, CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result((pContext->*pfn)(pArgs[0].AsInt()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
typedef bool (*Fn_Q_RB)(void*, uint64_t);
// src: FUN_0044af70 (server.dll:0x44af70)
bool FUN_0044af70(Fn_Q_RB pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pContext, ScriptArg_Raw(&pArgs[0]));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
