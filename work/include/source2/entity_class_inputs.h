#pragma once
// src: disasm server.dll:0x4354c0 (CBaseModelEntity getter, one input), 0x3b0cf0, 0x3ce580, client.dll:0x2f92d0;
//      public Source 2 SDK entity2/entityclass.h (CEntityClass: `EntInput_t* m_pInputs`, `int m_nInputCount`;
//      EntInput_t itself is only forward-declared there) and tier1/utldelegateimpl.h (the delegate).
// Input table of an entity class: the 0x30-byte entries a class getter builds in a guarded function-local static and
// hands to its CEntityClass (+0x08 pointer, +0x10 count: the public m_pInputs / m_nInputCount).
#include "entity_class_init.h"
#include "tier1/utldelegate.h"

#include "variant.h" // CVariant
class CEntityInstance;

namespace EntityClassInit {

// Adapter between the entity I/O call and one handler parameter list: it receives the entry's delegate and the full
// argument set and calls the bound handler with the arguments that handler declares.
// guess: template name, parameter names and the types of the pointer arguments. Evidence for the shape:
// server.dll:0x3c67e0 (handler takes the three register arguments and the value: `mov r10,[rcx+8]; mov rax,[rsp+0x38];
// mov rcx,[rcx]; mov [rsp+0x28],rax; jmp r10`), 0x3c67a0 (handler takes one 0x28-byte record built from
// r9, rdx, r8, the value pointer and the 32-bit fifth argument), 0x433bd0 (handler takes a float parsed from the
// value). The fourth argument is an entity (the SetRenderAttribute handler reads its identity at +0x10); the sixth is
// not read by any adapter.
template <typename... Args>
struct CEntInputInvoker {
    static void Invoke(const CUtlAbstractDelegate* pDelegate, CEntityInstance* pCaller, void* pContext,
                       CEntityInstance* pActivator, int nOutputID, void* pReserved, const CVariant* pValue);
};

// guess: member names (m_nFlags and m_pDescription are zero / null in every shipped table) and the constructor
// spelling. The delegate is default-constructed (both words zeroed: client.dll:0x2f9523 / 0x2f9533) and then bound
// in place with a null object, which is what leaves the function stored before the object pointer.
struct EntInput_t {
    typedef void (*Invoker_t)(const CUtlAbstractDelegate*, CEntityInstance*, void*, CEntityInstance*, int, void*,
                              const CVariant*);

    template <class T, typename... Args>
    EntInput_t(const char* pszName, void (T::*pfnHandler)(Args...)) {
        m_pszName = pszName;
        m_nFlags = 0;
        m_pDescription = nullptr;
        m_Delegate.bindmemfunc(static_cast<T*>(nullptr), pfnHandler);
        m_pfnInvoke = &CEntInputInvoker<Args...>::Invoke;
    }

    typedef utldelegate::ClosurePtr<void (utldelegate::GenericClass::*)()> Closure_t;
    // guess: name. The table binds a null object: this binds the handler to one entity (server.dll:0xb31229).
    Closure_t BindTo(CEntityInstance* pEntity) const {
        Closure_t handler;
        handler.bindmemfunc(reinterpret_cast<utldelegate::GenericClass*>(
                                reinterpret_cast<char*>(pEntity) + reinterpret_cast<ptrdiff_t>(m_Delegate.GetClosureThis())),
                            m_Delegate.GetClosureMemPtr());
        return handler;
    }
    const char* m_pszName;                                                     // +0x00
    int32_t m_nFlags;                                                          // +0x08
    void* m_pDescription;                                                      // +0x10
    utldelegate::ClosurePtr<void (utldelegate::GenericClass::*)()> m_Delegate; // +0x18 (object, function)
    Invoker_t m_pfnInvoke;                                                     // +0x28
};
static_assert(sizeof(EntInput_t) == 0x30, "EntInput_t size");
static_assert(offsetof(EntInput_t, m_pfnInvoke) == 0x28, "EntInput_t::m_pfnInvoke");

// Only the name and the entry size are known (server.dll:0xb31490 walks the table in 0x10-byte steps).
struct EntOutput_t {
    const char* m_pszName;    // +0x00
    uint32_t m_nUnreferenced08; // +0x08 guess: use not known
    uint32_t m_nOffset;         // +0x0c place of the CEntityIOOutput in the instance (server.dll:0xb32960)
};
static_assert(sizeof(EntOutput_t) == 0x10, "EntOutput_t size");

} // namespace EntityClassInit

// One table entry: DEFINE_ENTITY_INPUT("SetRenderAttribute", CBaseModelEntity, InputSetRenderAttribute).
// guess: macro names.
#define DEFINE_ENTITY_INPUT(inputName, className, handler) EntInput_t(inputName, &className::handler)

// The getter of a class with an input table: _ENTITY_CLASS_GETTER of entity_class_init.h with the table between the
// script description and the component stores (the shipped order).
#define _ENTITY_CLASS_GETTER_INPUTS(className, scriptDescExpr, componentExpr, ...) \
    CEntityClass* GetEntityClass_##className() { \
        static CEntityClass s_class; \
        CEntityClass* pClass = g_pEntityClass_##className; \
        if (!pClass) { \
            EntClassInfo_t* pInfo = className##_ClassInfo::GetEntityClassInfo(); \
            pClass = &s_class; \
            g_pEntityClass_##className = pClass; \
            EntClassInfo_t* pBaseInfo = pInfo->m_pBaseClassInfo; \
            s_class.m_pClassInfo = pInfo; \
            s_class.m_pBaseClassInfo = pBaseInfo; \
            pInfo->m_pEntityClass = &s_class; \
            s_class.m_pScriptDesc = scriptDescExpr; \
            static EntInput_t s_inputs[] = {__VA_ARGS__}; \
            s_class.m_pInputs = s_inputs; \
            s_class.m_nInputCount = sizeof(s_inputs) / sizeof(s_inputs[0]); \
            s_class.m_pComponentOverrides = componentExpr; \
        } \
        return pClass; \
    }

#define ENTITY_CLASS_GETTER_INPUTS(className, scriptClassName, ...) \
    _ENTITY_CLASS_GETTER_INPUTS(className, GetScriptDesc<scriptClassName>(), nullptr, __VA_ARGS__)

#define ENTITY_CLASS_GETTER_INPUTS_COMPONENT(className, scriptClassName, componentClassName, ...) \
    _ENTITY_CLASS_GETTER_INPUTS(className, GetScriptDesc<scriptClassName>(), \
                                componentClassName##_ComponentInfo::GetComponentInfo(), __VA_ARGS__)
