// src: RTTI (.?AVIGameModelInfo@@, .?AVIAppSystem@@, .?AVISaveRestoreDataMgr@@ in host.dll);
//      reuses work/include/source2/host_systems.h read-only.
// Reconstructed host.dll scalar deleting destructors:
//   CGameModelInfoClient (0x1e5ef0, 157 B, sizeof 0x40),
//   CSaveRestoreDataMgr (0x1ed950, 157 B, sizeof 0x30).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/host_systems.h"

void operator delete(void* pMem, size_t nSize) noexcept; // host.dll:0x2a8218

// ---- IGameModelInfo / CGameModelInfoClient (sizeof 0x40; vtable 0x33d930) ----
class IGameModelInfo {
public:
    virtual ~IGameModelInfo() {}
};

template <class IBase>
class CAppSystemDtorBase : public IBase {
public:
    CUtlVectorKV3<void*> m_vecEntries; // +0x08..+0x20
    int32_t m_nConnectCount;           // +0x20
};

class CGameModelInfoClient : public CAppSystemDtorBase<IGameModelInfo> {
public:
    CGameModelInfoClient() {}

    uint64_t m_nReserved28; // +0x28
    uint64_t m_nReserved30; // +0x30
    uint64_t m_nReserved38; // +0x38
};
static_assert(sizeof(CGameModelInfoClient) == 0x40, "CGameModelInfoClient size");

// ---- ISaveRestoreDataMgr / CSaveRestoreDataMgr (sizeof 0x30; vtable 0x33ea08) ----
class ISaveRestoreDataMgr {
public:
    virtual ~ISaveRestoreDataMgr() {}
};

class CSaveRestoreDataMgrDtor : public CAppSystemDtorBase<ISaveRestoreDataMgr> {
public:
    CSaveRestoreDataMgrDtor() {}

    uint64_t m_nReserved28; // +0x28
};
static_assert(sizeof(CSaveRestoreDataMgrDtor) == 0x30, "CSaveRestoreDataMgrDtor size");

void EmitHostScalarDtors() {
    CGameModelInfoClient modelInfo;
    CSaveRestoreDataMgrDtor saveMgr;
    (void)modelInfo;
    (void)saveMgr;
}
