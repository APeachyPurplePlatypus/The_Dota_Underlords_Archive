// src: FUN_0071d5a0 family: VScript binding wrappers with many arguments (server.dll)
// Same template as 0x413310_ScriptBind_StringArg.cpp and tus/vscript_binding_g15.cpp: argument count, null return and context
// checks, then the bound void function called with each argument converted (Vector, string, int, float, bool).
#include "include/script_bind_string_args.h"

typedef void (*Fn_I_I_Str_I4_F)(void*, int32_t, int32_t, const char*, int32_t, int32_t, int32_t, int32_t, float);
// src: FUN_0071d5a0 (server.dll:0x71d5a0)
bool FUN_0071d5a0(Fn_I_I_Str_I4_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 8 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].m_int, pArgs[1].AsInt(), ScriptArg_AsString(&pArgs[2]), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_Vec_F_I4_B_F)(void*, const Vector&, const Vector&, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071de10 (server.dll:0x71de10)
bool FUN_0071de10(Fn_Vec_Vec_F_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 9 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsFloat(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsBool(), pArgs[8].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_Vec_Vec_I4_B_F)(void*, const Vector&, const Vector&, const Vector&, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071df80 (server.dll:0x71df80)
bool FUN_0071df80(Fn_Vec_Vec_Vec_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 9 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsVector(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsBool(), pArgs[8].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_Str_F_I4_B_F)(void*, const Vector&, const char*, float, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071e0f0 (server.dll:0x71e0f0)
bool FUN_0071e0f0(Fn_Vec_Str_F_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 9 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsCString(), pArgs[2].AsFloat(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsBool(), pArgs[8].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_I_Str_F_I4_F)(void*, const Vector&, int32_t, const char*, float, int32_t, int32_t, int32_t, int32_t, float);
// src: FUN_0071e320 (server.dll:0x71e320)
bool FUN_0071e320(Fn_Vec_I_Str_F_I4_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 9 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsInt(), ScriptArg_AsString(&pArgs[2]), pArgs[3].AsFloat(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsInt(), pArgs[8].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_CStr_Str_I4_B_F)(void*, const Vector&, const char*, const char*, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071e760 (server.dll:0x71e760)
bool FUN_0071e760(Fn_Vec_CStr_Str_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 9 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsCString(), ScriptArg_AsString(&pArgs[2]), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsInt(), pArgs[7].AsBool(), pArgs[8].AsFloat());
        return true;
    }
    return false;
}
typedef void (*Fn_Vec_Vec_I4_B_F)(void*, const Vector&, const Vector&, int32_t, int32_t, int32_t, int32_t, bool, float);
// src: FUN_0071ef10 (server.dll:0x71ef10)
bool FUN_0071ef10(Fn_Vec_Vec_I4_B_F pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 8 && !pReturn && pContext) {
        pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector(), pArgs[2].AsInt(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsInt(), pArgs[6].AsBool(), pArgs[7].AsFloat());
        return true;
    }
    return false;
}
