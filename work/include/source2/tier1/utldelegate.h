#pragma once
// src: public Source 2 SDK tier1/utldelegateimpl.h (Valve's copy of Don Clugston's FastDelegate: implementation in
//      namespace utldelegate, CUtlAbstractDelegate at global scope with m_pthis / m_pFunction, static-function hack
//      on, so a delegate is 16 bytes). Only the member-function binding path is declared here.
// The panorama headers keep their own two-pointer panorama::CUtlAbstractDelegate / CUtlDelegate (panorama_types.h,
// recorded symbols); this is the tier1 form for the game modules. Do not include both in a source that says
// `using namespace panorama`.
// Binary evidence that the game modules bind entity input handlers through exactly this code:
//   - bindmemfunc stores the function first and the object pointer after it (`m_pthis = Convert(pthis, fn,
//     m_pFunction)`): server.dll:0x435710..0x435733 (function, then object);
//   - on x64 a multiple-inheritance member pointer is 16 bytes = SINGLE_MEMFUNCPTR_SIZE + 2 * sizeof(int), so it
//     takes the SDK's "virtual inheritance" Convert, whose probe `(pthis->*ProbeFunc)()` cannot be folded because
//     the address of GenericVirtualClass::GetThis is taken: client.dll:0x2f9547 `xor ecx,ecx; call 0x74420`
//     (0x74420 = `mov rax,rcx; ret`), result stored as the object pointer. The probe appears in exactly the
//     registrations whose class has more than one base in the RTTI (client: every C_BaseEntity descendant;
//     server: CEnvCubemap, CEnvLightProbeVolume, CEnvCombinedLightProbeVolume = CBaseEntity + CBaseCubemap /
//     CBaseLightProbeVolume at +0x440) and in none of the single-inheritance ones (12 of 12 getters).
#include <stddef.h>

namespace utldelegate {

class __single_inheritance GenericClass;
class GenericClass {};

const int SINGLE_MEMFUNCPTR_SIZE = sizeof(void (GenericClass::*)());

template <int N>
struct SimplifyMemFunc;

template <>
struct SimplifyMemFunc<SINGLE_MEMFUNCPTR_SIZE> {
    template <class X, class XFuncType, class GenericMemFuncType>
    inline static GenericClass* Convert(X* pthis, XFuncType function_to_bind, GenericMemFuncType& bound_func) {
        bound_func = reinterpret_cast<GenericMemFuncType>(function_to_bind);
        return reinterpret_cast<GenericClass*>(pthis);
    }
};

struct MicrosoftVirtualMFP {
    void (GenericClass::*codeptr)();
    int delta;
    int vtable_index;
};

struct GenericVirtualClass : virtual public GenericClass {
    typedef GenericVirtualClass* (GenericVirtualClass::*ProbePtrType)();
    GenericVirtualClass* GetThis() { return this; }
};

template <>
struct SimplifyMemFunc<SINGLE_MEMFUNCPTR_SIZE + 2 * sizeof(int)> {
    template <class X, class XFuncType, class GenericMemFuncType>
    inline static GenericClass* Convert(X* pthis, XFuncType function_to_bind, GenericMemFuncType& bound_func) {
        union {
            XFuncType func;
            GenericClass* (X::*ProbeFunc)();
            MicrosoftVirtualMFP s;
        } u;
        u.func = function_to_bind;
        bound_func = reinterpret_cast<GenericMemFuncType>(u.s.codeptr);
        union {
            GenericVirtualClass::ProbePtrType virtfunc;
            MicrosoftVirtualMFP s;
        } u2;
        u2.virtfunc = &GenericVirtualClass::GetThis;
        u.s.codeptr = u2.s.codeptr;
        return (pthis->*u.ProbeFunc)();
    }
};

} // namespace utldelegate

class CUtlAbstractDelegate {
protected:
    typedef void (utldelegate::GenericClass::*GenericMemFuncType)();
    utldelegate::GenericClass* m_pthis;
    GenericMemFuncType m_pFunction;

public:
    CUtlAbstractDelegate() : m_pthis(0), m_pFunction(0) {}
    // src: public SDK tier1/utldelegateimpl.h (source-sdk-2013). The members are initialized in declaration order, object first:
    //      client.dll:0x2f8b10..0x2f8b2d (a delegate passed by value).
    CUtlAbstractDelegate(const CUtlAbstractDelegate& right) : m_pFunction(right.m_pFunction), m_pthis(right.m_pthis) {}

    // src: public SDK tier1/utldelegateimpl.h; the order of the two members in each body is the shipped one
    //      (server.dll:0xbf8318..0xbf8329 copy, 0xbf85c4..0xbf85d1 comparison)
    inline void SetMementoFrom(const CUtlAbstractDelegate& right) {
        m_pFunction = right.m_pFunction;
        m_pthis = right.m_pthis;
    }
    // src: public SDK; server.dll:0x773fa2 (element copy of a listener vector: function first, as in SetMementoFrom)
    inline CUtlAbstractDelegate& operator=(const CUtlAbstractDelegate& right) {
        SetMementoFrom(right);
        return *this;
    }
    // src: public SDK tier1/utldelegateimpl.h; object first (client.dll:0x319844, 0x319857)
    inline bool empty() const { return m_pthis == 0 && m_pFunction == 0; }
    inline bool IsEqual(const CUtlAbstractDelegate& x) const {
        if (m_pthis != x.m_pthis) {
            return false;
        }
        if (m_pFunction != x.m_pFunction) {
            return false;
        }
        return true;
    }
};

namespace utldelegate {

template <class GenericMemFunc>
class ClosurePtr : public CUtlAbstractDelegate {
public:
    template <class X, class XMemFunc>
    inline void bindmemfunc(X* pthis, XMemFunc function_to_bind) {
        m_pthis = SimplifyMemFunc<sizeof(function_to_bind)>::Convert(pthis, function_to_bind, m_pFunction);
    }
    inline GenericClass* GetClosureThis() const { return m_pthis; }
    inline GenericMemFunc GetClosureMemPtr() const { return reinterpret_cast<GenericMemFunc>(m_pFunction); }
};

} // namespace utldelegate

template <typename Signature>
class CUtlDelegate;

// guess: one variadic template in place of the SDK's numbered FastDelegate0..8 bases (same closure, same call).
template <typename R, typename... Params>
class CUtlDelegate<R(Params...)> {
    typedef R (utldelegate::GenericClass::*GenericMemFn)(Params...);
    utldelegate::ClosurePtr<GenericMemFn> m_Closure;

public:
    CUtlDelegate() {}
    // src: public SDK FastDelegate copy constructor: the closure is built empty, then CopyFrom (client.dll:0x7e2605..0x7e2644).
    CUtlDelegate(const CUtlDelegate& x) { m_Closure.SetMementoFrom(x.m_Closure); }
    template <class X, class Y>
    CUtlDelegate(Y* pthis, R (X::*function_to_bind)(Params...)) {
        m_Closure.bindmemfunc(static_cast<X*>(pthis), function_to_bind);
    }
    R operator()(Params... params) const {
        return (m_Closure.GetClosureThis()->*(m_Closure.GetClosureMemPtr()))(params...);
    }
    bool empty() const { return m_Closure.empty(); } // src: public SDK name
    // src: public SDK name; the event system takes the closure by reference (client.dll:0x83dd4e)
    const CUtlAbstractDelegate& GetAbstractDelegate() const { return m_Closure; }
};
