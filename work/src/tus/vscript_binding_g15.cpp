// src: disasm server.dll & client.dll VScript ScriptBindingFunc template wrappers (21 pairs = 42 rows)
#include "source2/vscript_binding_g15.h"

bool ScriptBind_Void_I32_F32_F32(void (*pfn)(void*, int32_t, float, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 3 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].m_int, pArgs[1].AsFloat(), pArgs[2].AsFloat());
    return true;
}

bool ScriptBind_Void_I32_F32(void (*pfn)(void*, int32_t, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].m_int, pArgs[1].AsFloat());
    return true;
}

bool ScriptBind_Void_I32_F32_Bool_F32(void (*pfn)(void*, int32_t, float, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 4 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].m_int, pArgs[1].AsFloat(), pArgs[2].AsBool(), pArgs[3].AsFloat());
    return true;
}

bool ScriptBind_Void_I32_4Int_Bool_F32(void (*pfn)(void*, int32_t, int32_t, int32_t, int32_t, int32_t, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 7 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].m_int, pArgs[1].AsInt(), pArgs[2].AsInt(), pArgs[3].AsInt(), pArgs[4].AsInt(), pArgs[5].AsBool(), pArgs[6].AsFloat());
    return true;
}

bool ScriptBind_Void_Vec_Str_F32_Bool_F32(void (*pfn)(void*, const Vector&, const char*, float, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 5 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsCString(), pArgs[2].AsFloat(), pArgs[3].AsBool(), pArgs[4].AsFloat());
    return true;
}

bool ScriptBind_Void_Int(void (*pfn)(void*, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].AsInt());
    return true;
}

bool ScriptBind_Void_F32(void (*pfn)(void*, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].AsFloat());
    return true;
}

bool ScriptBind_Void_Vec(void (*pfn)(void*, const Vector&), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].AsVector());
    return true;
}

bool ScriptBind_Void_Vec_Vec(void (*pfn)(void*, const Vector&, const Vector&), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || pReturn != nullptr || !pContext) {
        return false;
    }
    pfn(pContext, pArgs[0].AsVector(), pArgs[1].AsVector());
    return true;
}

bool ScriptBind_Bool_Int(bool (*pfn)(void*, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 1 || !pReturn || !pContext) {
        return false;
    }
    {
        int32_t nArg0 = pArgs[0].AsInt();
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pContext, nArg0);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Int_Void(int32_t (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = pfn(pContext);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_VecPtr_Void(const Vector* (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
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

bool ScriptBind_F32_Void(float (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_FLOAT;
        result.m_nFlags = 0;
        result.m_float = pfn(pContext);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Handle_Void(ScriptHandle_t (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_HSCRIPT;
        result.m_nFlags = 0;
        result.m_pHandle = pfn(pContext).m_pHandle;
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Bool_Void(bool (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pContext);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_IntVal_Void(ScriptIntValue_t (CScriptBoundObject::*pfn)(), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 0 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = (pContext->*pfn)().m_nValue;
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Vec_I32_Vec(Vector (CScriptBoundObject::*pfn)(int32_t, const Vector&), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result((pContext->*pfn)(pArgs[0].m_int, pArgs[1].AsVector()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_QAng_I32_QAng(QAngle (CScriptBoundObject::*pfn)(int32_t, const QAngle&), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result((pContext->*pfn)(pArgs[0].m_int, pArgs[1].AsQAngle()));
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_F32_I32_F32(float (*pfn)(void*, int32_t, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        float flArg1 = pArgs[1].AsFloat();
        int32_t nArg0 = pArgs[0].m_int;
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_FLOAT;
        result.m_nFlags = 0;
        result.m_float = pfn(pContext, nArg0, flArg1);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Int_I32_Int(int32_t (*pfn)(void*, int32_t, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        int32_t nArg1 = pArgs[1].AsInt();
        int32_t nArg0 = pArgs[0].m_int;
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_INTEGER;
        result.m_nFlags = 0;
        result.m_int = pfn(pContext, nArg0, nArg1);
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}

bool ScriptBind_Bool_I32_Bool(bool (*pfn)(void*, int32_t, bool), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn) {
    if (nArgs != 2 || !pReturn || !pContext) {
        return false;
    }
    {
        CScriptVariant result;
        result.m_nType = SCRIPT_FIELD_BOOLEAN;
        result.m_nFlags = 0;
        result.m_bool = pfn(pContext, pArgs[0].m_int, pArgs[1].AsBool());
        ScriptVariant_CommitReturn(result, pReturn);
    }
    ScriptVariant_EnsureReturnOwned(pReturn);
    return true;
}
