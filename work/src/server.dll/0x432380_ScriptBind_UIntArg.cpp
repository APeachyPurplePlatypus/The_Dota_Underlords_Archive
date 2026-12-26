// src: FUN_00432380 (server.dll:0x432380): VScript binding wrapper taking one unsigned 32-bit argument
// Same template as 0x413310_ScriptBind_StringArg.cpp; the argument is converted from float, double or integer storage.
#include "include/script_bind_string_args.h"

inline uint32_t ScriptArg_AsUInt32(const CScriptVariant* p) {
    if (p->m_nType == SCRIPT_FIELD_FLOAT) {
        return static_cast<uint32_t>(p->m_float);
    }
    if (p->m_nType == SCRIPT_FIELD_FLOAT64) {
        return static_cast<uint32_t>(p->m_double);
    }
    return p->m_uint;
}
typedef void (*Fn_U32)(void*, uint32_t);
// src: FUN_00432380 (server.dll:0x432380)
bool FUN_00432380(Fn_U32 pfn, void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs == 1 && !pReturn && pContext) {
        pfn(pContext, ScriptArg_AsUInt32(&pArgs[0]));
        return true;
    }
    return false;
}
