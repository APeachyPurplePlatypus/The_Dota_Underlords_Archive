#pragma once
// src: disasm server.dll / client.dll VScript ScriptBindingFunc template wrappers:
//      0x71d330/0x722000 (118 B), 0x71d3b0/0x722080 (92 B), 0x71d410/0x7220e0 (115 B),
//      0x71d490/0x722160 (267 B), 0x71e270/0x722f40 (161 B),
//      0x3e4940/0x2a30b0 (105 B), 0x3e49b0/0x2a3120 (191 B), 0x3e4a70/0x2a31e0 (140 B),
//      0x3e4b00/0x2a3270 (141 B), 0x3e4b90/0x2a3300 (79 B), 0x3e4be0/0x2a3350 (142 B),
//      0x3e4cb0/0x2a3420 (141 B), 0x3c35b0/0x281cc0 (184 B), 0x3c3670/0x281d80 (188 B),
//      0x3c3840/0x281f50 (184 B), 0x3c3900/0x282010 (201 B), 0x3c39d0/0x2820e0 (156 B),
//      0x0ae9e0/0x253910 (151 B), 0x0aebd0/0x253ca0 (66 B), 0x0aec20/0x253cf0 (86 B),
//      0x0a0bf0/0x2539b0 (140 B);
//      reads frozen tier0_memalloc.h & mathlib_types.h read-only.
// Canonical Source 2 VScript typed function-binding wrapper header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/mathlib_types.h"

enum ScriptFieldType_t : int16_t {
    SCRIPT_FIELD_VOID       = 0,
    SCRIPT_FIELD_FLOAT      = 1,
    SCRIPT_FIELD_CSTRING    = 2,
    SCRIPT_FIELD_VECTOR     = 3,
    SCRIPT_FIELD_QUATERNION = 4,
    SCRIPT_FIELD_INTEGER    = 5,
    SCRIPT_FIELD_BOOLEAN    = 6,
    SCRIPT_FIELD_VECTOR2D   = 25,
    SCRIPT_FIELD_VECTOR4D   = 27,
    SCRIPT_FIELD_STRING     = 30,
    SCRIPT_FIELD_HSCRIPT    = 31,
    SCRIPT_FIELD_UINT64     = 33,
    SCRIPT_FIELD_FLOAT64    = 34,
    SCRIPT_FIELD_UINT32     = 37,
    SCRIPT_FIELD_QANGLE     = 39,
};

class CScriptBoundObject {};

struct ScriptIntValue_t {
    int32_t m_nValue;
    ScriptIntValue_t();
};
static_assert(sizeof(ScriptIntValue_t) == 4, "ScriptIntValue_t size");

struct ScriptHandle_t {
    void* m_pHandle;
};

extern const Vector g_vecScriptBindingZero; // src: server.dll:0x12557a0
extern const QAngle g_angScriptBindingZero; // src: server.dll:0x12557b0
extern const char g_szScriptBindingEmpty[]; // src: server.dll:0x1134be0

struct CScriptVariant {
    union {
        int32_t m_int;
        uint32_t m_uint;
        uint64_t m_uint64;
        float m_float;
        double m_double;
        bool m_bool;
        const Vector* m_pVector;
        const QAngle* m_pQAngle;
        const char* m_pszString;
        void* m_pHandle;
    };
    int16_t m_nType;   // +0x08
    uint16_t m_nFlags; // +0x0a

    CScriptVariant() : m_nType(SCRIPT_FIELD_VOID), m_nFlags(0) {}
    CScriptVariant(float flVal) { m_nType = SCRIPT_FIELD_FLOAT; m_nFlags = 0; m_float = flVal; }
    CScriptVariant(int32_t nVal) { m_nType = SCRIPT_FIELD_INTEGER; m_nFlags = 0; m_int = nVal; }
    CScriptVariant(bool bVal) { m_nType = SCRIPT_FIELD_BOOLEAN; m_nFlags = 0; m_bool = bVal; }
    CScriptVariant(const Vector* pVec) { m_nType = SCRIPT_FIELD_VECTOR; m_nFlags = 0; m_pVector = pVec; }
    CScriptVariant(const Vector& vec) { m_nType = SCRIPT_FIELD_VECTOR; m_nFlags = 0; m_pVector = &vec; }
    CScriptVariant(const QAngle* pAng) { m_nType = SCRIPT_FIELD_QANGLE; m_nFlags = 0; m_pQAngle = pAng; }
    CScriptVariant(const QAngle& ang) { m_nType = SCRIPT_FIELD_QANGLE; m_nFlags = 0; m_pQAngle = &ang; }
    CScriptVariant(const char* pszStr) { m_nType = SCRIPT_FIELD_STRING; m_nFlags = 0; m_pszString = pszStr; }
    CScriptVariant(ScriptHandle_t hVal) { m_nType = SCRIPT_FIELD_HSCRIPT; m_nFlags = 0; m_pHandle = hVal.m_pHandle; }

    ~CScriptVariant() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pHandle);
        }
    }

    void AssignTo(CScriptVariant* pDest) const; // src: server.dll:0x0a3130, client.dll:0x255250
    void MakeOwned(bool bTransfer);             // src: server.dll:0x0a0f30, client.dll:0x254df0

    float AsFloat() const {
        return (m_nType == SCRIPT_FIELD_FLOAT64) ? static_cast<float>(m_double) : m_float;
    }

    int32_t AsInt() const {
        if (m_nType == SCRIPT_FIELD_FLOAT) {
            return static_cast<int32_t>(m_float);
        }
        if (m_nType == SCRIPT_FIELD_FLOAT64) {
            return static_cast<int32_t>(m_double);
        }
        return m_int;
    }

    bool AsBool() const {
        return m_bool;
    }

    const Vector& AsVector() const {
        return m_pVector ? *m_pVector : g_vecScriptBindingZero;
    }

    const QAngle& AsQAngle() const {
        return m_pQAngle ? *m_pQAngle : g_angScriptBindingZero;
    }

    const char* AsCString() const {
        return m_pszString ? m_pszString : g_szScriptBindingEmpty;
    }
};
static_assert(sizeof(CScriptVariant) == 16, "CScriptVariant size");
static_assert(offsetof(CScriptVariant, m_nType) == 8, "CScriptVariant::m_nType offset");
static_assert(offsetof(CScriptVariant, m_nFlags) == 10, "CScriptVariant::m_nFlags offset");

inline void ScriptVariant_CommitReturn(const CScriptVariant& value, CScriptVariant* pReturn) {
    value.AssignTo(pReturn);
}

inline void ScriptVariant_EnsureReturnOwned(CScriptVariant* pReturn) {
    int16_t nType = pReturn->m_nType;
    if (nType == SCRIPT_FIELD_VECTOR ||
        nType == SCRIPT_FIELD_QUATERNION ||
        nType == SCRIPT_FIELD_VECTOR2D ||
        nType == SCRIPT_FIELD_VECTOR4D ||
        nType == SCRIPT_FIELD_QANGLE) {
        pReturn->MakeOwned(false);
    }
}

// Void-return VScript member-function binding wrappers
bool ScriptBind_Void_I32_F32_F32(void (*pfn)(void*, int32_t, float, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_I32_F32(void (*pfn)(void*, int32_t, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_I32_F32_Bool_F32(void (*pfn)(void*, int32_t, float, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_I32_4Int_Bool_F32(void (*pfn)(void*, int32_t, int32_t, int32_t, int32_t, int32_t, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_Vec_Str_F32_Bool_F32(void (*pfn)(void*, const Vector&, const char*, float, bool, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_Int(void (*pfn)(void*, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_F32(void (*pfn)(void*, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_Vec(void (*pfn)(void*, const Vector&), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Void_Vec_Vec(void (*pfn)(void*, const Vector&, const Vector&), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);

// Value-return VScript member-function binding wrappers
bool ScriptBind_Bool_Int(bool (*pfn)(void*, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Int_Void(int32_t (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_VecPtr_Void(const Vector* (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_F32_Void(float (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Handle_Void(ScriptHandle_t (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Bool_Void(bool (*pfn)(void*), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_IntVal_Void(ScriptIntValue_t (CScriptBoundObject::*pfn)(), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Vec_I32_Vec(Vector (CScriptBoundObject::*pfn)(int32_t, const Vector&), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_QAng_I32_QAng(QAngle (CScriptBoundObject::*pfn)(int32_t, const QAngle&), CScriptBoundObject* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_F32_I32_F32(float (*pfn)(void*, int32_t, float), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Int_I32_Int(int32_t (*pfn)(void*, int32_t, int32_t), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
bool ScriptBind_Bool_I32_Bool(bool (*pfn)(void*, int32_t, bool), void* pContext, CScriptVariant* pArgs, int nArgs, CScriptVariant* pReturn);
