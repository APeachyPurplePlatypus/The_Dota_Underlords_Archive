#pragma once
// src: disasm server.dll / client.dll VScript class-description builders (BEGIN_SCRIPTDESC family):
//      server 0x427f00 CBaseEntity ("Root class of all server-side entities"), 0x42eef0 CBaseModelEntity,
//      0x441020 CParticleSystem, 0x87e5a0 CLogicScript, 0x09f420 CPointClientUIWorldPanel, 0x81f800 CEnvEntityMaker.
// Structure and macro names follow the public vscript/ivscript.h + vscript_templates.h (Source SDK 2013 and the
// public Dota SDK: ScriptClassDesc_t, ScriptFunctionBinding_t, ScriptFuncDescriptor_t, BEGIN_SCRIPTDESC /
// DEFINE_SCRIPTFUNC / END_SCRIPTDESC, ScriptAddFunctionToClassDescNamed, ScriptInitMemberFunctionBinding_,
// ScriptInitMemberFuncDescriptor_ with its `if (0) {} else { ... }` block).
// Differences from the SDK read from the builders' stores:
//   - the class description is heap allocated once and kept in a function-local static pointer;
//   - the base description getter takes no argument (every call site passes nothing in rcx);
//   - parameter types live in a fixed byte array behind a signed byte count (+0x1a/+0x1b);
//   - a descriptor counts its trailing FIELD_VARIANT parameters (+0x19, -1 until computed);
//   - a descriptor may carry a NUL-separated parameter name list (+0x28);
//   - the binding points back at its class description (+0x30, m_pClassDesc as in the Dota SDK), set by the
//     add-function macro before the description (bindings with an empty description, whose "" literal sits in
//     a register, store the owner first: client 0x29efc0 CTakeDamageInfo).
#include <stddef.h>
#include <stdint.h>

#include "../tier0_memalloc.h"
#include "../tier1/utlvector.h"
#include "hscript.h"

#include "../fieldtype.h" // enum fieldtype_t (moved unchanged, rt1 2026-11-29: shared with variant.h / entity_io.h)
typedef fieldtype_t ScriptDataType_t;

class Vector;
class QAngle;
struct Vector2D;
class Quaternion;
struct CUtlStringToken;
class CBaseHandle;
class IScriptInstanceHelper;
struct ScriptClassDesc_t;

// ---- type deduction (Source 1 ScriptDeducer / ScriptDeduceType) ----
// src: bindings whose return type has no deducer keep FIELD_TYPEUNKNOWN (0x1d), e.g. the enum-returning
//      GetVRControllerType (server 0x442f30) and the sequence-handle getters of CBodyComponent (server 0x0a3d00)
template <typename T> struct ScriptDeducer { enum { FIELD_TYPE = FIELD_TYPEUNKNOWN }; };
#define DECLARE_DEDUCE_FIELDTYPE(fieldType, type) \
    template <> struct ScriptDeducer<type> { enum { FIELD_TYPE = fieldType }; };
DECLARE_DEDUCE_FIELDTYPE(FIELD_VOID, void)
DECLARE_DEDUCE_FIELDTYPE(FIELD_FLOAT32, float)
DECLARE_DEDUCE_FIELDTYPE(FIELD_CSTRING, const char*)
DECLARE_DEDUCE_FIELDTYPE(FIELD_CSTRING, char*)
DECLARE_DEDUCE_FIELDTYPE(FIELD_VECTOR, Vector)
DECLARE_DEDUCE_FIELDTYPE(FIELD_VECTOR, const Vector&)
DECLARE_DEDUCE_FIELDTYPE(FIELD_INT32, int)
DECLARE_DEDUCE_FIELDTYPE(FIELD_BOOLEAN, bool)
DECLARE_DEDUCE_FIELDTYPE(FIELD_CHARACTER, char)
DECLARE_DEDUCE_FIELDTYPE(FIELD_HSCRIPT, HSCRIPT)
DECLARE_DEDUCE_FIELDTYPE(FIELD_QANGLE, QAngle)
DECLARE_DEDUCE_FIELDTYPE(FIELD_QANGLE, const QAngle&)
DECLARE_DEDUCE_FIELDTYPE(FIELD_QUATERNION, Quaternion)
DECLARE_DEDUCE_FIELDTYPE(FIELD_QUATERNION, const Quaternion&)
DECLARE_DEDUCE_FIELDTYPE(FIELD_VECTOR2D, Vector2D)
DECLARE_DEDUCE_FIELDTYPE(FIELD_VECTOR2D, const Vector2D&)
DECLARE_DEDUCE_FIELDTYPE(FIELD_EHANDLE, CBaseHandle)
DECLARE_DEDUCE_FIELDTYPE(FIELD_UINT32, unsigned int)
DECLARE_DEDUCE_FIELDTYPE(FIELD_UINT64, unsigned long long)
DECLARE_DEDUCE_FIELDTYPE(FIELD_VARIANT, ScriptVariant_t)
DECLARE_DEDUCE_FIELDTYPE(FIELD_UTLSTRINGTOKEN, CUtlStringToken)
#define ScriptDeduceType(T) ((ScriptDataType_t)ScriptDeducer<T>::FIELD_TYPE)

// guess: fixed parameter type list; byte count at +0x1a, types from +0x1b up to the +0x28 field
struct ScriptParameterTypes_t {
    ScriptParameterTypes_t() : m_nCount(0) {}
    int Count() const { return m_nCount; }
    ScriptDataType_t operator[](int i) const { return m_Types[i]; }
    void AddToTail(ScriptDataType_t type) {
        m_Types[m_nCount] = type;
        ++m_nCount;
    }

    int8_t m_nCount;                 // +0x00
    ScriptDataType_t m_Types[13];    // +0x01
};
static_assert(sizeof(ScriptParameterTypes_t) == 14, "ScriptParameterTypes_t size");

struct ScriptFuncDescriptor_t {
    ScriptFuncDescriptor_t()
        : m_pszScriptName(nullptr), m_pszFunction(nullptr), m_pszDescription(nullptr),
          m_ReturnType(FIELD_TYPEUNKNOWN), m_nDefaultParams(-1), m_pszParameterNames(nullptr) {}

    // guess: counts the trailing FIELD_VARIANT parameters (script callers may omit them)
    void CountDefaultParams() {
        m_nDefaultParams = 0;
        for (int i = m_Parameters.Count() - 1; i >= 0; --i) {
            if (m_Parameters[i] != FIELD_VARIANT)
                break;
            ++m_nDefaultParams;
        }
    }

    const char* m_pszScriptName;        // +0x00
    const char* m_pszFunction;          // +0x08
    const char* m_pszDescription;       // +0x10
    ScriptDataType_t m_ReturnType;      // +0x18
    int8_t m_nDefaultParams;            // +0x19 guess: trailing variant count, -1 until computed
    ScriptParameterTypes_t m_Parameters; // +0x1a
    const char* m_pszParameterNames;    // +0x28 guess: "tok\0flDefault" style NUL-separated names
};
static_assert(offsetof(ScriptFuncDescriptor_t, m_ReturnType) == 0x18, "m_ReturnType");
static_assert(offsetof(ScriptFuncDescriptor_t, m_Parameters) == 0x1a, "m_Parameters");
static_assert(offsetof(ScriptFuncDescriptor_t, m_pszParameterNames) == 0x28, "m_pszParameterNames");
static_assert(sizeof(ScriptFuncDescriptor_t) == 0x30, "ScriptFuncDescriptor_t size");

typedef bool (*ScriptBindingFunc_t)(void* pFunction, void* pContext, CScriptVariant* pArguments, int nArguments, CScriptVariant* pReturn);

enum ScriptFuncBindingFlags_t {
    SF_MEMBER_FUNC = 0x01,
};

struct ScriptFunctionBinding_t {
    ScriptFunctionBinding_t() : m_pClassDesc(nullptr) {}
    ScriptFuncDescriptor_t m_desc;    // +0x00
    ScriptClassDesc_t* m_pClassDesc;  // +0x30
    ScriptBindingFunc_t m_pfnBinding; // +0x38
    void* m_pFunction;                // +0x40
    unsigned m_flags;                 // +0x48
};
static_assert(sizeof(ScriptFunctionBinding_t) == 0x50, "ScriptFunctionBinding_t size");

struct ScriptClassDesc_t {
    ScriptClassDesc_t()
        : m_pszScriptName(nullptr), m_pszClassname(nullptr), m_pszDescription(nullptr), m_pBaseDesc(nullptr),
          m_pfnConstruct(nullptr), m_pfnDestruct(nullptr), pHelper(nullptr) {}

    const char* m_pszScriptName;                            // +0x00
    const char* m_pszClassname;                             // +0x08
    const char* m_pszDescription;                           // +0x10
    ScriptClassDesc_t* m_pBaseDesc;                         // +0x18
    CUtlVector<ScriptFunctionBinding_t> m_FunctionBindings; // +0x20
    void* (*m_pfnConstruct)();                              // +0x38
    void (*m_pfnDestruct)(void*);                           // +0x40
    IScriptInstanceHelper* pHelper;                         // +0x48
};
static_assert(offsetof(ScriptClassDesc_t, m_FunctionBindings) == 0x20, "m_FunctionBindings");
static_assert(offsetof(ScriptClassDesc_t, pHelper) == 0x48, "pHelper");
static_assert(sizeof(ScriptClassDesc_t) == 0x50, "ScriptClassDesc_t size");

// ---- per-class description getter (Source 1 GetScriptDesc<T>; no argument in Source 2 call sites) ----
template <typename T> ScriptClassDesc_t* GetScriptDesc();
#define GetScriptDescForClass(className) GetScriptDesc<className>()

// The CEntityInstance description getter lives in the entity library (client.dll:0xaf4d00) and keeps the SDK's
// dummy class-pointer argument: the one game call site, the C_BaseEntity builder client.dll:0x2fdfc0, passes
// null in rcx. Game-class getters take no argument.
class CEntityInstance;
ScriptClassDesc_t* GetScriptDesc(CEntityInstance* pDummy); // src: client.dll:0xaf4d00
template <> inline ScriptClassDesc_t* GetScriptDesc<CEntityInstance>() {
    return GetScriptDesc((CEntityInstance*)nullptr);
}

// ---- signature deduction (SDK ScriptDeduceFunctionSignature; one overload per arity and constness, generated by
//      macro as in vscript_templates.h DEFINE_MEMBER_FUNC_TYPE_DEDUCER / DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER) ----
#define SCRIPT_TEMPLATE_ARGS_0
#define SCRIPT_FUNC_ARGS_0
#define SCRIPT_PUSH_ARGS_0
#define SCRIPT_TEMPLATE_ARGS_1 SCRIPT_TEMPLATE_ARGS_0, typename A1
#define SCRIPT_FUNC_ARGS_1 A1
#define SCRIPT_PUSH_ARGS_1 SCRIPT_PUSH_ARGS_0 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A1));
#define SCRIPT_TEMPLATE_ARGS_2 SCRIPT_TEMPLATE_ARGS_1, typename A2
#define SCRIPT_FUNC_ARGS_2 SCRIPT_FUNC_ARGS_1, A2
#define SCRIPT_PUSH_ARGS_2 SCRIPT_PUSH_ARGS_1 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A2));
#define SCRIPT_TEMPLATE_ARGS_3 SCRIPT_TEMPLATE_ARGS_2, typename A3
#define SCRIPT_FUNC_ARGS_3 SCRIPT_FUNC_ARGS_2, A3
#define SCRIPT_PUSH_ARGS_3 SCRIPT_PUSH_ARGS_2 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A3));
#define SCRIPT_TEMPLATE_ARGS_4 SCRIPT_TEMPLATE_ARGS_3, typename A4
#define SCRIPT_FUNC_ARGS_4 SCRIPT_FUNC_ARGS_3, A4
#define SCRIPT_PUSH_ARGS_4 SCRIPT_PUSH_ARGS_3 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A4));
#define SCRIPT_TEMPLATE_ARGS_5 SCRIPT_TEMPLATE_ARGS_4, typename A5
#define SCRIPT_FUNC_ARGS_5 SCRIPT_FUNC_ARGS_4, A5
#define SCRIPT_PUSH_ARGS_5 SCRIPT_PUSH_ARGS_4 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A5));
#define SCRIPT_TEMPLATE_ARGS_6 SCRIPT_TEMPLATE_ARGS_5, typename A6
#define SCRIPT_FUNC_ARGS_6 SCRIPT_FUNC_ARGS_5, A6
#define SCRIPT_PUSH_ARGS_6 SCRIPT_PUSH_ARGS_5 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A6));
#define SCRIPT_TEMPLATE_ARGS_7 SCRIPT_TEMPLATE_ARGS_6, typename A7
#define SCRIPT_FUNC_ARGS_7 SCRIPT_FUNC_ARGS_6, A7
#define SCRIPT_PUSH_ARGS_7 SCRIPT_PUSH_ARGS_6 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A7));
#define SCRIPT_TEMPLATE_ARGS_8 SCRIPT_TEMPLATE_ARGS_7, typename A8
#define SCRIPT_FUNC_ARGS_8 SCRIPT_FUNC_ARGS_7, A8
#define SCRIPT_PUSH_ARGS_8 SCRIPT_PUSH_ARGS_7 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A8));
#define SCRIPT_TEMPLATE_ARGS_9 SCRIPT_TEMPLATE_ARGS_8, typename A9
#define SCRIPT_FUNC_ARGS_9 SCRIPT_FUNC_ARGS_8, A9
#define SCRIPT_PUSH_ARGS_9 SCRIPT_PUSH_ARGS_8 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A9));
#define SCRIPT_TEMPLATE_ARGS_10 SCRIPT_TEMPLATE_ARGS_9, typename A10
#define SCRIPT_FUNC_ARGS_10 SCRIPT_FUNC_ARGS_9, A10
#define SCRIPT_PUSH_ARGS_10 SCRIPT_PUSH_ARGS_9 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A10));
#define SCRIPT_TEMPLATE_ARGS_11 SCRIPT_TEMPLATE_ARGS_10, typename A11
#define SCRIPT_FUNC_ARGS_11 SCRIPT_FUNC_ARGS_10, A11
#define SCRIPT_PUSH_ARGS_11 SCRIPT_PUSH_ARGS_10 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A11));
#define SCRIPT_TEMPLATE_ARGS_12 SCRIPT_TEMPLATE_ARGS_11, typename A12
#define SCRIPT_FUNC_ARGS_12 SCRIPT_FUNC_ARGS_11, A12
#define SCRIPT_PUSH_ARGS_12 SCRIPT_PUSH_ARGS_11 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A12));
#define SCRIPT_TEMPLATE_ARGS_13 SCRIPT_TEMPLATE_ARGS_12, typename A13
#define SCRIPT_FUNC_ARGS_13 SCRIPT_FUNC_ARGS_12, A13
#define SCRIPT_PUSH_ARGS_13 SCRIPT_PUSH_ARGS_12 pDesc->m_Parameters.AddToTail(ScriptDeduceType(A13));

#define DEFINE_MEMBER_FUNC_TYPE_DEDUCER(N) \
    template <typename OBJECT_TYPE_PTR, typename FUNC_CLASS, typename R SCRIPT_TEMPLATE_ARGS_##N> \
    inline void ScriptDeduceFunctionSignature(ScriptFuncDescriptor_t* pDesc, OBJECT_TYPE_PTR, R (FUNC_CLASS::*)(SCRIPT_FUNC_ARGS_##N)) { \
        pDesc->m_ReturnType = ScriptDeduceType(R); \
        SCRIPT_PUSH_ARGS_##N \
    }
#define DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(N) \
    template <typename OBJECT_TYPE_PTR, typename FUNC_CLASS, typename R SCRIPT_TEMPLATE_ARGS_##N> \
    inline void ScriptDeduceFunctionSignature(ScriptFuncDescriptor_t* pDesc, OBJECT_TYPE_PTR, R (FUNC_CLASS::*)(SCRIPT_FUNC_ARGS_##N) const) { \
        pDesc->m_ReturnType = ScriptDeduceType(R); \
        SCRIPT_PUSH_ARGS_##N \
    }

DEFINE_MEMBER_FUNC_TYPE_DEDUCER(0)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(1)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(2)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(3)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(4)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(5)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(6)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(7)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(8)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(9)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(10)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(11)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(12)
DEFINE_MEMBER_FUNC_TYPE_DEDUCER(13)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(0)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(1)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(2)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(3)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(4)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(5)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(6)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(7)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(8)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(9)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(10)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(11)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(12)
DEFINE_CONST_MEMBER_FUNC_TYPE_DEDUCER(13)

// ---- binding thunks (Source 1 CMemberScriptBindingN<...>::Call; instantiated where defined) ----
template <typename OBJECT_TYPE_PTR, typename FUNCTION_TYPE>
class CMemberScriptBinding {
public:
    static bool Call(void* pFunction, void* pContext, CScriptVariant* pArguments, int nArguments, CScriptVariant* pReturn);
};
template <typename OBJECT_TYPE_PTR, typename FUNCTION_TYPE>
inline ScriptBindingFunc_t ScriptCreateBinding(OBJECT_TYPE_PTR, FUNCTION_TYPE) {
    return &CMemberScriptBinding<OBJECT_TYPE_PTR, FUNCTION_TYPE>::Call;
}

// SDK ScriptConvertFuncPtrToVoid: a single-inheritance member function pointer is the code address; a
// multiple-inheritance one (16 bytes on x64: address + this adjustment) is accepted when its adjustment is zero.
// src: the builders of multiple-inheritance classes (server 0x445e00 CPhysicsProp, 0x939db0 CSceneEntity, client
//      0x27c390 C_EnvTimeOfDay2) are byte-identical only when the bound class really has two bases; the SDK tests
//      sizeof(void*) + sizeof(int), which is the 32-bit size of the same representation.
template <typename FUNCPTR_TYPE>
inline void* ScriptConvertFuncPtrToVoid(FUNCPTR_TYPE pFunc) {
    if (sizeof(FUNCPTR_TYPE) == sizeof(void*)) {
        union FuncPtrConvert {
            void* p;
            FUNCPTR_TYPE pFunc;
        };
        FuncPtrConvert convert;
        convert.pFunc = pFunc;
        return convert.p;
    }
    else if (sizeof(FUNCPTR_TYPE) == sizeof(void*) + sizeof(void*)) {
        struct MicrosoftUnknownMFP {
            void* p;
            int m_delta;
        };
        union FuncPtrConvertMI {
            MicrosoftUnknownMFP mfp;
            FUNCPTR_TYPE pFunc;
        };
        FuncPtrConvertMI convert;
        convert.mfp.p = nullptr;
        convert.mfp.m_delta = -1;
        convert.pFunc = pFunc;
        if (convert.mfp.m_delta == 0)
            return convert.mfp.p;
    }
    return nullptr;
}

// ---- description macros ----
#define BEGIN_SCRIPTDESC(className, baseClass, description) \
    BEGIN_SCRIPTDESC_NAMED(className, baseClass, #className, description)
#define BEGIN_SCRIPTDESC_ROOT(className, description) \
    BEGIN_SCRIPTDESC_ROOT_NAMED(className, #className, description)

#define BEGIN_SCRIPTDESC_NAMED(className, baseClass, scriptName, description) \
    _BEGIN_SCRIPTDESC_ALLOC(className, description) \
    ScriptInitClassDescNamed(pDesc, className, GetScriptDescForClass(baseClass), scriptName); \
    ScriptClassDesc_t* pInstanceHelperBase = pDesc->m_pBaseDesc; \
    while (pInstanceHelperBase) { \
        if (pInstanceHelperBase->pHelper) { \
            pDesc->pHelper = pInstanceHelperBase->pHelper; \
            break; \
        } \
        pInstanceHelperBase = pInstanceHelperBase->m_pBaseDesc; \
    }

#define BEGIN_SCRIPTDESC_ROOT_NAMED(className, scriptName, description) \
    _BEGIN_SCRIPTDESC_ALLOC(className, description) \
    ScriptInitClassDescNamed(pDesc, className, nullptr, scriptName);

// Static-library builders (entity2 / vscript library range: client.dll >= 0xa44650, server.dll >= 0xb0fe80) keep
// the description pointer in a variable with external linkage: their stores stay in source order (pointer,
// description, names, base), which the compiler only does when the pointer may alias the new object
// (client 0xa6ccc0 CScriptKeyValues, 0xa6d230, 0xa6cec0). The Source 1 SDK also has a namespace-scope
// g_<class>_ScriptDesc object. Library sources define VSCRIPT_DESC_GLOBAL_POINTER before including this header;
// game-area builders are only reproduced by the function-local static.
#ifdef VSCRIPT_DESC_GLOBAL_POINTER
#define _BEGIN_SCRIPTDESC_ALLOC(className, description) \
    ScriptClassDesc_t* g_p##className##_ScriptDesc; /* guess: name after the SDK's g_<class>_ScriptDesc */ \
    template <> ScriptClassDesc_t* GetScriptDesc<className>() { \
        if (g_p##className##_ScriptDesc) \
            return g_p##className##_ScriptDesc; \
        typedef className _className; \
        ScriptClassDesc_t* pDesc = new ScriptClassDesc_t; \
        g_p##className##_ScriptDesc = pDesc; \
        pDesc->m_pszDescription = description;
#else
#define _BEGIN_SCRIPTDESC_ALLOC(className, description) \
    template <> ScriptClassDesc_t* GetScriptDesc<className>() { \
        static ScriptClassDesc_t* s_pDesc = nullptr; \
        if (s_pDesc) \
            return s_pDesc; \
        typedef className _className; \
        ScriptClassDesc_t* pDesc = new ScriptClassDesc_t; \
        s_pDesc = pDesc; \
        pDesc->m_pszDescription = description;
#endif

#define ScriptInitClassDescNamed(pClassDesc, class, pBaseClassDesc, scriptName) \
    do { \
        (pClassDesc)->m_pszScriptName = scriptName; \
        (pClassDesc)->m_pszClassname = #class; \
        (pClassDesc)->m_pBaseDesc = pBaseClassDesc; \
    } while (0)

#define END_SCRIPTDESC() \
        return pDesc; \
    }

// src: public SDK vscript_templates.h CScriptConstructor / ivscript.h DEFINE_SCRIPT_CONSTRUCTOR; the
//      CScriptNativeOutputs builder (client.dll:0xa6cec0) stores a construct helper (`new T`, client.dll:0xa6dd70)
//      at +0x38 and a destruct helper (client.dll:0xa6e100) at +0x40
template <typename T>
class CScriptConstructor {
public:
    static void* Construct() { return new T; }
    static void Destruct(void* p) { delete (T*)p; }
};
#define ScriptAddConstructorToClassDesc(pClassDesc, class) \
    do { \
        (pClassDesc)->m_pfnConstruct = &CScriptConstructor<class>::Construct; \
        (pClassDesc)->m_pfnDestruct = &CScriptConstructor<class>::Destruct; \
    } while (0)
#define DEFINE_SCRIPT_CONSTRUCTOR() ScriptAddConstructorToClassDesc(pDesc, _className);

#define DEFINE_SCRIPTFUNC(func, description) DEFINE_SCRIPTFUNC_NAMED(func, #func, description)
#define DEFINE_SCRIPTFUNC_NAMED(func, scriptName, description) \
    ScriptAddFunctionToClassDescNamed(pDesc, _className, func, scriptName, description);
#define DEFINE_SCRIPTFUNC_PARAMS(func, scriptName, description, paramNames) \
    do { \
        static const char s_szParamNames[] = paramNames; \
        ScriptAddFunctionToClassDescNamedWithParams(pDesc, _className, func, scriptName, description, s_szParamNames); \
    } while (0);

#define ScriptInitMemberFuncDescriptor_(pDesc, class, func, scriptName) \
    if (0) {} else { (pDesc)->m_pszScriptName = scriptName; (pDesc)->m_pszFunction = #func; ScriptDeduceFunctionSignature(pDesc, (class*)(0), &class::func); (pDesc)->CountDefaultParams(); }

#define ScriptInitMemberFunctionBinding_(pScriptFunction, class, func, scriptName) \
    do { \
                ScriptInitMemberFuncDescriptor_((&(pScriptFunction)->m_desc), class, func, scriptName); \
        (pScriptFunction)->m_pfnBinding = ScriptCreateBinding(((class*)0), &class::func); \
        (pScriptFunction)->m_pFunction = ScriptConvertFuncPtrToVoid(&class::func); \
        (pScriptFunction)->m_flags = SF_MEMBER_FUNC; \
    } while (0)
#define ScriptInitMemberFunctionBindingNamed(pScriptFunction, class, func, scriptName) \
    ScriptInitMemberFunctionBinding_(pScriptFunction, class, func, scriptName)

#define ScriptAddFunctionToClassDescNamed(pClassDesc, class, func, scriptName, description) \
    do { \
        ScriptFunctionBinding_t* pBinding = &((pClassDesc)->m_FunctionBindings[(pClassDesc)->m_FunctionBindings.AddToTail()]); \
        pBinding->m_pClassDesc = pClassDesc; \
        pBinding->m_desc.m_pszDescription = description; \
        ScriptInitMemberFunctionBindingNamed(pBinding, class, func, scriptName); \
    } while (0)
#define ScriptAddFunctionToClassDescNamedWithParams(pClassDesc, class, func, scriptName, description, paramNames) \
    do { \
        ScriptFunctionBinding_t* pBinding = &((pClassDesc)->m_FunctionBindings[(pClassDesc)->m_FunctionBindings.AddToTail()]); \
        pBinding->m_pClassDesc = pClassDesc; \
        pBinding->m_desc.m_pszDescription = description; \
        ScriptInitMemberFunctionBindingNamed(pBinding, class, func, scriptName); \
        pBinding->m_desc.m_pszParameterNames = paramNames; \
    } while (0)
