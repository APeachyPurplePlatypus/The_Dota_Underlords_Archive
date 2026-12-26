#pragma once
// src: public/tier1/functors.h (CRefCounted1<CFunctor, CRefCountServiceBase<true, CRefMT>>, CFunctor2, CFunctor3);
//      RTTI (.?AV?$CFunctor2@P6AXV?$CUtlDelegate@$$A6AXAEBVCEntityMessageRemoveAllDecals_t@@@Z@@VCEntityMessageRemoveAllDecals_t@@@Z...@@,
//            .?AV?$CFunctor2@P6AXV?$CUtlDelegate@$$A6AXAEBVCUserMessageCameraTransition_t@@@Z@@VCUserMessageCameraTransition_t@@@Z...@@,
//            .?AV?$CFunctor2@P6AXV?$CUtlDelegate@$$A6AXAEBVCUserMessageVoiceMask_t@@@Z@@VCUserMessageVoiceMask_t@@@Z...@@,
//            .?AV?$CFunctor2@P6AXV?$CUtlDelegate@$$A6AXAEBVCUserMsg_ParticleManager_t@@@Z@@VCUserMsg_ParticleManager_t@@@Z...@@,
//            .?AV?$CFunctor3@P6AXPEAVKeyValues3@@UKV3ID_t@@VCUtlString@@@Z...@@);
//      disasm server.dll:0x209900 (59 B exact-refs), client.dll:0x226f30 (59 B exact-refs),
//             client.dll:0x7e98f0 (72 B exact-refs), 0x8371d0 (72 B exact-refs), 0x8b0c00 (72 B), 0x72d400 (78 B exact-refs),
//             server.dll:0x1fd3e0 (87 B).
// Reconstructed Source 2 header: tier1/functor_refcounted.h
// (reads frozen tier1/kv3.h and real generated usermessages.pb.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "kv3.h"
#include "usermessages.pb.h"

struct IRefCountedFunctor {
    virtual ~IRefCountedFunctor() {}
    virtual bool OnFinalRelease() { return true; }
    long m_nRefCount;
};

struct CFunctorBase {
    virtual ~CFunctorBase() {}
    uint64_t m_nFlags;
};

class CFunctorRefCounted : public CFunctorBase, public IRefCountedFunctor {
public:
    virtual void Invoke() = 0;
    virtual int Release(); // src: server.dll:0x209900, client.dll:0x226f30 (59 B x2, exact-refs)
};

struct CUtlDelegateRaw {
    void* m_pObj;
    void* m_pFn;
    CUtlDelegateRaw(const CUtlDelegateRaw& other) {
        m_pFn = other.m_pFn;
        m_pObj = other.m_pObj;
    }
};

class CEntityMessageRemoveAllDecals_t : public CEntityMessageRemoveAllDecals {
public:
    ~CEntityMessageRemoveAllDecals_t() override {}
};

class CUserMessageCameraTransition_t : public CUserMessageCameraTransition {
public:
    ~CUserMessageCameraTransition_t() override {}
};

class CUserMessageVoiceMask_t : public CUserMessageVoiceMask {
public:
    ~CUserMessageVoiceMask_t() override {}
};

class CUserMsg_ParticleManager_t : public CUserMsg_ParticleManager {
public:
    ~CUserMsg_ParticleManager_t() override {}
};

template <class TMsg>
class CFunctor2UserMsg : public CFunctorRefCounted {
public:
    void (*m_pfnCallback)(CUtlDelegateRaw, TMsg);
    CUtlDelegateRaw m_Delegate;
    TMsg m_Msg;

    void Invoke() override {
        m_pfnCallback(m_Delegate, m_Msg);
    }
};

class CFunctor3KV3 : public CFunctorRefCounted {
public:
    void (*m_pfnCallback)(KeyValues3*, CKV3FormatInfo, CUtlStringKV3);
    KeyValues3* m_pKV;
    CKV3FormatInfo m_ID;
    CUtlStringKV3 m_sName;

    void Invoke() override; // src: server.dll:0x1fd3e0 (87 B)
};
