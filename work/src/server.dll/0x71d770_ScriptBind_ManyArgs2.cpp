// src: FUN_0071d770 family: VScript binding wrappers with ten or more arguments, continued (server.dll)
// Same template as 0x71d5a0_ScriptBind_ManyArgs.cpp: argument count, null return and context checks, then the bound void
// function called with each argument converted (Vector, QAngle, string, int, float, bool).
#include "include/script_bind_string_args.h"

typedef void (*Fn_V4_CStr_I4_F)(void*, const Vector&, const Vector&, const Vector&, const Vector&, const char*, int32_t, int32_t, int32_t, int32_t, float);
// src: FUN_0071d770 (server.dll:0x71d770)
bool FUN_0071d770(Fn_V4_CStr_I4_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsVector(), pArgs[3].AsVector(), pArgs[4].AsCString(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsInt(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V2_F_I5_B_F)(void*, const Vector&, const Vector&, float, int32_t, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071d920 (server.dll:0x71d920)
bool FUN_0071d920(Fn_V2_F_I5_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsFloat(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsBool(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V2_F2_I4_B_F)(void*, const Vector&, const Vector&, float, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071dad0 (server.dll:0x71dad0)
bool FUN_0071dad0(Fn_V2_F2_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsFloat(), pArgs[3].AsFloat(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsBool(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V_F3_I4_B_F)(void*, const Vector&, float, float, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071dc70 (server.dll:0x71dc70)
bool FUN_0071dc70(Fn_V_F3_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsFloat(), pArgs[2].AsFloat(), pArgs[3].AsFloat(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsBool(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Str_A2_I4_A2_F)(void*, const char*, const QAngle&, const QAngle&, int32_t, int32_t, int32_t, int32_t, const QAngle&, const QAngle&, float);
// src: FUN_0071e530 (server.dll:0x71e530)
bool FUN_0071e530(Fn_Str_A2_I4_A2_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsString(&pArgs[0]), pArgs[1].AsQAngle(), pArgs[2].AsQAngle(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsQAngle(), pArgs[8].AsQAngle(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V_CStr_F2_I4_B_F)(void*, const Vector&, const char*, float, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071e940 (server.dll:0x71e940)
bool FUN_0071e940(Fn_V_CStr_F2_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsCString(), pArgs[2].AsFloat(), pArgs[3].AsFloat(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsBool(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V_F_I4_B_F)(void*, const Vector&, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071eae0 (server.dll:0x71eae0)
bool FUN_0071eae0(Fn_V_F_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 8 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsFloat(), pArgs[2].AsInt(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsBool(), pArgs[7].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_V3_CStr_I4_B_F)(void*, const Vector&, const Vector&, const Vector&, const char*, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071ec30 (server.dll:0x71ec30)
bool FUN_0071ec30(Fn_V3_CStr_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 10 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsVector(), pArgs[3].AsCString(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsBool(), pArgs[9].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Ang_Ang_I4_F)(void*, const QAngle&, const QAngle&, int32_t, int32_t, int32_t, int32_t, float);
// src: FUN_0071edd0 (server.dll:0x71edd0)
bool FUN_0071edd0(Fn_Ang_Ang_I4_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 7 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsQAngle(), pArgs[1].AsQAngle(), pArgs[2].AsInt(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsFloat());
        return true;
    }
    return false;
}
