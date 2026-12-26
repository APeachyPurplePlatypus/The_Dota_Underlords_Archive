#pragma once
// src: RTTI (.?AV?$CMemberFunctor7@PEAVISaveRestoreFileSystem@@P81@EAA?AW4FSAsyncStatus_t@@PEBDPEBXH_N2PEAPEAUFSAsyncControl_t__@@0@ZV?$CUtlEnvelope@PEBD@@PEAXH_N_NPEAPEAU3@PEBDV?$CRefCounted1@VCFunctor@@V?$CRefCountServiceBase@$00VCRefMT@@@@@@VCFuncMemPolicyNone@@@@,
//            .?AVCStatusTagProxy@@, .?AVIAnimTagListener@@);
//      disasm server.dll:0x771c90 (80 B, exact-refs) / 0x6f13f0 (160 B),
//             client.dll:0x729670 (80 B, exact-refs) / 0x5e4820 (160 B).
// Source 2 async save-restore functor & status-tag animation listener proxy
// (reuses frozen saverestore_filesystem.h, footstep_landed_tag_listener.h, econ_recipe_utlvector.h read-only).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier0_memalloc.h"
#include "econ_recipe_utlvector.h"
#include "saverestore_filesystem.h"
#include "footstep_landed_tag_listener.h"

// ---- CMemberFunctor7<ISaveRestoreFileSystem*, ...> (80 B x2, exact-refs) ----
enum FSAsyncStatus_t {
    FSASYNC_OK = 0
};

struct FSAsyncControl_t__;

template <typename T>
struct CUtlEnvelope {
    T m_Data;
};

class CFunctor {
public:
    virtual ~CFunctor() {}
    virtual void operator()() = 0;
};

class CRefMT {};

template <int Mode, typename TLock>
class CRefCountServiceBase {
public:
    // volatile: atomic reference count modified via interlocked refcount operations
    volatile long m_nRef;
};

template <typename TBase, typename TRefSvc>
class CRefCounted1 : public TBase, public TRefSvc {
public:
    uint8_t m_OpaqueRefPad[0x10]; // RULE-EXCEPTION: filler-member, opaque refcounted functor base padding before functor payload (+0x20)
};

class CFuncMemPolicyNone {};

template <typename TPtr, typename TFunc, typename P1, typename P2, typename P3, typename P4, typename P5, typename P6, typename P7, typename TBase, typename TMemPolicy>
class CMemberFunctor7 : public TBase {
public:
    TFunc m_pfn; // +0x20
    TPtr m_pObj; // +0x28
    P1 m_p1;     // +0x30
    P2 m_p2;     // +0x38
    P3 m_p3;     // +0x40
    P4 m_p4;     // +0x44
    P5 m_p5;     // +0x45
    P6 m_p6;     // +0x48
    P7 m_p7;     // +0x50

    void operator()() override {
        (m_pObj->*m_pfn)(m_p1.m_Data ? m_p1.m_Data : "", m_p2, m_p3, m_p4, m_p5, m_p6, m_p7);
    }
};

using SaveRestoreAsyncWriteFn = FSAsyncStatus_t (ISaveRestoreFileSystem::*)(
    const char*, const void*, int, bool, bool, FSAsyncControl_t__**, const char*);
