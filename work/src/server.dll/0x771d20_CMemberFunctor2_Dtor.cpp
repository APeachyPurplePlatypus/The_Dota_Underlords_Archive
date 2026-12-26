// src: RTTI (.?AV?$CMemberFunctor2@PEAVCEntity2SaveRestore@@P81@EAAXPEBD0@ZV?$CUtlEnvelope@PEBD@@V2@V?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@)
//      server.dll:0xeee838 (vtable) -> thunk 0x781a24 -> scalar deleting destructor 0x771d20 (79 B).
#include "source2/entity2saverestore.h"
#include "source2/tier1/functors.h"
#include "source2/tier1/utlstring.h"

template <typename T>
class CUtlEnvelope {
public:
    T m_data;
};

template <>
class CUtlEnvelope<const char*> {
public:
    operator const char*() const { return m_string.Get(); }

    CUtlString m_string;
};

template <class OBJECT_TYPE_PTR, typename FUNCTION_TYPE, typename ARG_TYPE_1, typename ARG_TYPE_2, class FUNCTOR_BASE,
          class MEM_POLICY = CFuncMemPolicyNone>
class CMemberFunctor2 : public FUNCTOR_BASE {
public:
    CMemberFunctor2(OBJECT_TYPE_PTR pObject, FUNCTION_TYPE pfnProxied, const ARG_TYPE_1& arg1, const ARG_TYPE_2& arg2)
        : m_pfnProxied(pfnProxied), m_pObject(pObject), m_arg1(arg1), m_arg2(arg2) {}

    void operator()() override { (m_pObject->*m_pfnProxied)(m_arg1, m_arg2); }

    FUNCTION_TYPE m_pfnProxied; // +0x20
    OBJECT_TYPE_PTR m_pObject;  // +0x28
    ARG_TYPE_1 m_arg1;          // +0x30
    ARG_TYPE_2 m_arg2;          // +0x38
};

using Entity2SaveRestoreTwoStrFn = void (CEntity2SaveRestore::*)(const char*, const char*);
template class CMemberFunctor2<CEntity2SaveRestore*, Entity2SaveRestoreTwoStrFn, CUtlEnvelope<const char*>,
                               CUtlEnvelope<const char*>, CFunctorBase_t, CFuncMemPolicyNone>;
