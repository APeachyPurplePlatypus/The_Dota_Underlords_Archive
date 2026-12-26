#pragma once
// src: public SDK tier1/functors.h, tier1/refcount.h; RTTI class hierarchy of
//      CFunctor2<void(*)(CUtlDelegate<void(const T&)>, T), ..., CRefCounted1<CFunctor, CRefCountServiceBase<1, CRefMT>>>
//      (client.dll vtables 0xe81ab8 at +0x00 and 0xe81af8 at +0x10): IRefCounted has no destructor, the service part holds it.
#include <stdint.h>

class __declspec(novtable) IRefCounted { // public SDK: abstract_class
public:
    virtual int AddRef() = 0;
    virtual int Release() = 0;
};

class __declspec(novtable) CFunctor : public IRefCounted {
public:
    virtual void operator()() = 0;

    uint32_t m_nUserID; // +0x08
};

class CRefMT {};

template <bool bSelfDelete, typename CRefThreading = CRefMT>
class __declspec(novtable) CRefCountServiceBase { // public SDK: NO_VTABLE
public:
    CRefCountServiceBase() : m_iRefs(1) {}
    virtual ~CRefCountServiceBase() {}
    virtual bool OnFinalRelease() { return true; }

    // volatile: changed through interlocked operations from several threads
    volatile long m_iRefs; // +0x08
};

template <class BASE1, class REFCOUNT_SERVICE>
class __declspec(novtable) CRefCounted1 : public BASE1, public REFCOUNT_SERVICE { // public SDK: NO_VTABLE
public:
    virtual ~CRefCounted1() {}
    int AddRef() override;
    int Release() override; // src: client.dll:0x226f30 (recorded as CFunctorRefCounted::Release)
};

typedef CRefCounted1<CFunctor, CRefCountServiceBase<true, CRefMT> > CFunctorBase_t; // guess: name of the short form
static_assert(sizeof(CFunctorBase_t) == 0x20, "CRefCounted1<CFunctor> size");

template <typename FUNC_TYPE, typename ARG_TYPE_1, class FUNCTOR_BASE>
class CFunctor1 : public FUNCTOR_BASE {
public:
    CFunctor1(FUNC_TYPE pfnProxied, const ARG_TYPE_1& arg1) : m_pfnProxied(pfnProxied), m_arg1(arg1) {}

    void operator()() override { m_pfnProxied(m_arg1); }

    FUNC_TYPE m_pfnProxied; // +0x20
    ARG_TYPE_1 m_arg1;
};

template <typename FUNC_TYPE, typename ARG_TYPE_1, typename ARG_TYPE_2, class FUNCTOR_BASE>
class CFunctor2 : public FUNCTOR_BASE {
public:
    CFunctor2(FUNC_TYPE pfnProxied, const ARG_TYPE_1& arg1, const ARG_TYPE_2& arg2) : m_pfnProxied(pfnProxied), m_arg1(arg1), m_arg2(arg2) {}

    void operator()() override { m_pfnProxied(m_arg1, m_arg2); }

    FUNC_TYPE m_pfnProxied; // +0x20
    ARG_TYPE_1 m_arg1;
    ARG_TYPE_2 m_arg2;
};

// Member function without arguments. Type name: RTTI server.dll:0xeee870
class CFuncMemPolicyNone {};

template <class OBJECT_TYPE_PTR, typename FUNCTION_TYPE, class FUNCTOR_BASE, class MEM_POLICY = CFuncMemPolicyNone>
class CMemberFunctor0 : public FUNCTOR_BASE {
public:
    CMemberFunctor0(OBJECT_TYPE_PTR pObject, FUNCTION_TYPE pfnProxied) : m_pfnProxied(pfnProxied), m_pObject(pObject) {}

    void operator()() override { (m_pObject->*m_pfnProxied)(); }

    FUNCTION_TYPE m_pfnProxied; // +0x20
    OBJECT_TYPE_PTR m_pObject;
};

// src: public SDK tier1/functors.h CreateFunctor
template <typename OBJECT_TYPE, typename FUNCTION_CLASS, typename FUNCTION_RETTYPE>
inline CFunctor* CreateFunctor(OBJECT_TYPE* pObject, FUNCTION_RETTYPE (FUNCTION_CLASS::*pfnProxied)()) {
    typedef FUNCTION_RETTYPE (FUNCTION_CLASS::*FuncType)();
    return new CMemberFunctor0<OBJECT_TYPE*, FuncType, CFunctorBase_t>(pObject, pfnProxied);
}

template <typename FUNCTION_RETTYPE, typename FUNCTION_ARG_TYPE_1, typename ARG_TYPE_1>
inline CFunctor* CreateFunctor(FUNCTION_RETTYPE (*pfnProxied)(FUNCTION_ARG_TYPE_1), const ARG_TYPE_1& arg1) {
    typedef FUNCTION_RETTYPE (*FuncType)(FUNCTION_ARG_TYPE_1);
    return new CFunctor1<FuncType, ARG_TYPE_1, CFunctorBase_t>(pfnProxied, arg1);
}

template <typename FUNCTION_RETTYPE, typename FUNCTION_ARG_TYPE_1, typename FUNCTION_ARG_TYPE_2, typename ARG_TYPE_1, typename ARG_TYPE_2>
inline CFunctor* CreateFunctor(FUNCTION_RETTYPE (*pfnProxied)(FUNCTION_ARG_TYPE_1, FUNCTION_ARG_TYPE_2), const ARG_TYPE_1& arg1,
                               const ARG_TYPE_2& arg2) {
    typedef FUNCTION_RETTYPE (*FuncType)(FUNCTION_ARG_TYPE_1, FUNCTION_ARG_TYPE_2);
    return new CFunctor2<FuncType, ARG_TYPE_1, ARG_TYPE_2, CFunctorBase_t>(pfnProxied, arg1, arg2);
}
