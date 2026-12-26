// src: FUN_413310 family: VScript binding wrappers taking a string argument (server.dll)
#include "include/script_bind_string_args.h"
inline float ScriptArg_AsFloat(const CScriptVariant* p) { return p->AsFloat(); }
inline int ScriptArg_AsInt(const CScriptVariant* p) { return p->AsInt(); }
inline const Vector& ScriptArg_AsVec(const CScriptVariant* p) { return p->AsVector(); }

typedef void (*Fn_Str_Q)(void*, const char*, uint64_t);
typedef void (*Fn_Q_Str_Q)(void*, uint64_t, const char*, uint64_t);
// src: FUN_00413310 (server.dll:0x413310)
bool FUN_00413310(Fn_Q_Str_Q pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_Raw(&pArgs[0]), ScriptArg_AsString(&pArgs[1]), ScriptArg_Raw(&pArgs[2]));
        return true;
    }
    return false;
}
typedef void (*Fn_I_Str_Q)(void*, int, const char*, uint64_t);
// src: FUN_004133c0 (server.dll:0x4133c0)
bool FUN_004133c0(Fn_I_Str_Q pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsInt(&pArgs[0]), ScriptArg_AsString(&pArgs[1]), ScriptArg_Raw(&pArgs[2]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_I)(void*, const char*, int);
// src: FUN_00432090 (server.dll:0x432090)
bool FUN_00432090(Fn_Str_I pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsInt(&pArgs[1]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_F_F)(void*, const char*, float, float);
// src: FUN_00432c40 (server.dll:0x432c40)
bool FUN_00432c40(Fn_Str_F_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsFloat(&pArgs[1]), ScriptArg_AsFloat(&pArgs[2]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Q_F)(void*, const char*, uint64_t, float);
// src: FUN_00432e60 (server.dll:0x432e60)
bool FUN_00432e60(Fn_Str_Q_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 3 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_Raw(&pArgs[1]), ScriptArg_AsFloat(&pArgs[2]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_F)(void*, const char*, float);
// src: FUN_004331d0 (server.dll:0x4331d0)
bool FUN_004331d0(Fn_Str_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsFloat(&pArgs[1]));
        return true;
    }
    return false;
}
typedef void (*Fn_Q_Str)(void*, uint64_t, const char*);
// src: FUN_004335a0 (server.dll:0x4335a0)
bool FUN_004335a0(Fn_Q_Str pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_Raw(&pArgs[0]), ScriptArg_AsString(&pArgs[1]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Vec)(void*, const char*, Vector);
// src: FUN_004337d0 (server.dll:0x4337d0)
bool FUN_004337d0(Fn_Str_Vec pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_AsVec(&pArgs[1]));
        return true;
    }
    return false;
}
typedef void (*Fn_Str_B)(void*, const char*, bool);
// src: FUN_004338a0 (server.dll:0x4338a0)
bool FUN_004338a0(Fn_Str_B pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), pArgs[1].AsBool());
        return true;
    }
    return false;
}
typedef void (*Fn_Str_Var)(void*, const char*, const CScriptVariant*);
// src: FUN_00433950 (server.dll:0x433950)
bool FUN_00433950(Fn_Str_Var pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), &pArgs[1]);
        return true;
    }
    return false;
}
// src: FUN_004134a0 (server.dll:0x4134a0)
bool FUN_004134a0(Fn_Str_Q pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 2 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), ScriptArg_Raw(&pArgs[1]));
        return true;
    }
    return false;
}
