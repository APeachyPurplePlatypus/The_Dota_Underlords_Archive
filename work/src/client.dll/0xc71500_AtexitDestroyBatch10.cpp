// src: Batch 10 atexit destructors in client.dll (11 RVAs / 1,206 B, tier1 domain >= 0xa44650):
//      - 3 protobuf MessageLite dtors (0xc71500 CMsgGCToClientEventInfo_Currency,
//        0xc763b0 CClientReconnectInfo, 0xc841e0 CMsgTEFizz);
//      - 8 CAutoGameSystem / CGameEventListener dtors (0xc714c0, 0xc73dd0,
//        0xc76a70 ClientModeShared, 0xc7c2f0, 0xc7f2f0 CDirtySpatialPartitionEntityList,
//        0xc800c0 CUserCmd+CGameEventListener, 0xc80a60 CPerfVisualBenchmark, 0xc81dd0).
//      Reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Protobuf MessageLite + InternalMetadataWithArenaBase ----
namespace google {
namespace protobuf {

class UnknownFieldSet {
public:
    void* m_pFields; // +0x00
    void Clear() {
        if (m_pFields != nullptr) ClearFallback();
    }
private:
    void ClearFallback(); // src: client.dll:0x9cb140
};

namespace internal {

class InternalMetadataWithArenaBase {
public:
    void* ptr_; // +0x00 (bit 0 marks heap-allocated Container)

    struct Container {
        UnknownFieldSet unknown_fields;
        void* arena;
        ~Container() {
            unknown_fields.Clear();
        }
    };

    bool have_unknown_fields() const {
        return (reinterpret_cast<uintptr_t>(ptr_) & 1) != 0;
    }

    Container* PtrValue() const {
        return reinterpret_cast<Container*>(reinterpret_cast<uintptr_t>(ptr_) & ~static_cast<uintptr_t>(1));
    }

    void* arena() const {
        return have_unknown_fields() ? PtrValue()->arena : PtrValue();
    }

    void Reset() {
        if (have_unknown_fields() && arena() == nullptr) {
            delete PtrValue();
        }
        ptr_ = nullptr;
    }

    ~InternalMetadataWithArenaBase() {
        Reset();
    }
};

} // namespace internal

class MessageLite {
public:
    virtual ~MessageLite() {}
};
static_assert(sizeof(MessageLite) == 0x08, "MessageLite size");

class Message : public MessageLite {};

} // namespace protobuf
} // namespace google

struct CClientBaseTempEntityListenerList {
    uint64_t m_aFields[8];
    void Shutdown(); // src: client.dll:0x2598d0
    ~CClientBaseTempEntityListenerList() { Shutdown(); }
};

class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CClientBaseTempEntityListenerList m_listeners; // +0x08..+0x48
};
static_assert(sizeof(CBaseTempEntity) == 0x48, "CBaseTempEntity size");

// src: RTTI .?AVCMsgGCToClientEventInfo_Currency@@
class CMsgGCToClientEventInfo_Currency : public google::protobuf::Message {
public:
    ~CMsgGCToClientEventInfo_Currency() override {}
    google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
};

// src: RTTI .?AVCClientReconnectInfo@@
class CClientReconnectInfo : public google::protobuf::Message {
public:
    ~CClientReconnectInfo() override {}
    google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
};

// src: RTTI .?AVCMsgTEFizz@@
class CMsgTEFizz : public google::protobuf::Message {
public:
    ~CMsgTEFizz() override {}
    google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
};

struct CBaseTempEntityFizz {
    CBaseTempEntity m_base; // +0x00..+0x48
    CMsgTEFizz m_msg;       // +0x48
};

// guess: global protobuf names from their .data RVAs
extern CMsgGCToClientEventInfo_Currency g_MsgEventInfoCurrency;
extern CClientReconnectInfo g_ClientReconnectInfo;
extern CBaseTempEntityFizz g_ClientTEFizz;

// client.dll:0xc71500 (106 B)
void __cdecl AtexitDestroyMsgEventInfoCurrency() { g_MsgEventInfoCurrency.~CMsgGCToClientEventInfo_Currency(); }
// client.dll:0xc763b0 (106 B)
void __cdecl AtexitDestroyClientReconnectInfo() { g_ClientReconnectInfo.~CClientReconnectInfo(); }
// client.dll:0xc841e0 (131 B)
void __cdecl AtexitDestroyClientTEFizz() { g_ClientTEFizz.~CBaseTempEntityFizz(); }

// ---- Tier1 helpers ----
struct CClientPurgedVectorRaw10 {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientPurgedVectorRaw10() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CClientUtlMemoryRaw10 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CClientUtlMemoryRaw10() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

// ---- IGameSystem / CAutoGameSystem / IGameEventListener2 / CGameEventListener ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    const char* m_pName; // +0x08
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(IGameEventListener2* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pClientGameEventManager; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pClientGameEventManager) {
                g_pClientGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered; // +0x08
};

class IClientMode {
public:
    virtual ~IClientMode() {}
};

// ---- 8 CAutoGameSystem / CGameEventListener dtors ----
void ClientCleanup_123970(void* pObj); // src: client.dll:0x123970
void ClientCleanup_11f2b0(void* pObj); // src: client.dll:0x11f2b0
void ClientCleanup_2d2850(void* pObj); // src: client.dll:0x2d2850
void ClientCleanup_70d160(void* pObj); // src: client.dll:0x70d160
void ClientCleanup_834d40(void* pObj); // src: client.dll:0x834d40
void ClientCleanup_834e70(void* pObj); // src: client.dll:0x834e70
void ClientCleanup_6b0b70(void* pObj); // src: client.dll:0x6b0b70
void ClientCleanup_126d30(void* pObj); // src: client.dll:0x126d30

// client.dll:0xc714c0 (46 B)
struct CClientBase11f2b0 {
    uint64_t m_aFields[9];
    ~CClientBase11f2b0() { ClientCleanup_11f2b0(this); }
};
struct CClientMember123970 {
    uint64_t m_nVal;
    ~CClientMember123970() { ClientCleanup_123970(this); }
};
struct CClientSystemWithBase10 {
    CClientBase11f2b0 m_base;
    CAutoGameSystem m_sys;
    uint64_t m_nField10;
    CClientMember123970 m_member;
};

// client.dll:0xc73dd0 (151 B)
struct CClientEventMemMember10 {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CClientUtlMemoryRaw10 m_mem; // +0x08..+0x18
    ~CClientEventMemMember10() { ClientCleanup_2d2850(this); }
};
class CClientEventListenerWithMem10 : public CGameEventListener {
public:
    CClientEventMemMember10 m_member; // +0x10
};

// client.dll:0xc76a70 (167 B) ClientModeShared
struct CClientModeHelper10 {
    uint64_t m_nVal00;
    uint64_t m_nVal08;
    uint64_t m_nVal10;
    uint64_t m_nVal18;
    ~CClientModeHelper10() { ClientCleanup_70d160(this); }
};
static_assert(sizeof(CClientModeHelper10) == 0x20, "CClientModeHelper10 size");
class ClientModeShared : public IClientMode, public CGameEventListener {
public:
    virtual ~ClientModeShared() {
        CClientModeHelper10* p = m_pHelper;
        m_pHelper = nullptr;
        if (p) {
            delete p;
        }
    }
    uint64_t m_nField18;
    uint64_t m_nField20;
    uint64_t m_nField28;
    uint64_t m_nField30;
    CClientModeHelper10* m_pHelper; // +0x38
};

// client.dll:0xc7c2f0 (96 B)
class CClientGameSystemWithMem10 : public CAutoGameSystem {
public:
    uint64_t m_nField10;              // +0x10
    CClientEventMemMember10 m_member; // +0x18
};

// client.dll:0xc7f2f0 (61 B) CDirtySpatialPartitionEntityList
struct CClientDirtySpatialInner10 {
    uint64_t m_nVal;
    ~CClientDirtySpatialInner10() { ClientCleanup_834e70(this); }
};
struct CClientDirtySpatialOuter10 {
    CClientDirtySpatialInner10 m_inner;
    ~CClientDirtySpatialOuter10() { ClientCleanup_834d40(this); }
};
class CDirtySpatialPartitionEntityList : public CAutoGameSystem {
public:
    virtual ~CDirtySpatialPartitionEntityList() {}
    uint64_t m_nField10;               // +0x10
    uint64_t m_nField18;               // +0x18
    CClientDirtySpatialOuter10 m_outer; // +0x20
};

// client.dll:0xc800c0 (104 B) CGameEventListener + CUserCmd
struct CClientTempEntityTail10 {
    void* m_vtable;
    void Shutdown(); // src: client.dll:0x2598d0
    ~CClientTempEntityTail10() {
        Shutdown();
    }
};
class CUserCmd {
public:
    virtual ~CUserCmd() {}
};
struct CClientEventWithUserCmd10 {
    CGameEventListener m_listener;
    CClientTempEntityTail10 m_base;
    uint64_t m_f08; uint64_t m_f10; uint64_t m_f18; uint64_t m_f20; uint64_t m_f28;
    uint64_t m_f30; uint64_t m_f38; uint64_t m_f40; uint64_t m_f48; uint64_t m_f50;
    uint64_t m_f58; uint64_t m_f60; uint64_t m_f68; uint64_t m_f70; uint64_t m_f78;
    uint64_t m_f80; uint64_t m_f88; uint64_t m_f90; uint64_t m_f98; uint64_t m_fA0;
    uint64_t m_fA8; uint64_t m_fB0; uint64_t m_fB8; uint64_t m_fC0;
    CUserCmd m_cmd;
};

// client.dll:0xc80a60 (151 B) CPerfVisualBenchmark
class CPerfVisualBenchmark : public CAutoGameSystem {
public:
    virtual ~CPerfVisualBenchmark() {}
    CClientPurgedVectorRaw10 m_vec; // +0x10
};

// client.dll:0xc81dd0 (108 B)
struct CClientSysInner10 {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CClientUtlMemoryRaw10 m_mem; // +0x08..+0x18
    ~CClientSysInner10() { ClientCleanup_126d30(this); }
};
struct CClientSysOuter10 {
    CClientSysInner10 m_inner;
    ~CClientSysOuter10() { ClientCleanup_6b0b70(this); }
};
class CClientGameSystem108 : public CAutoGameSystem {
public:
    uint64_t m_nField10;
    uint64_t m_nField18;
    CClientSysOuter10 m_outer; // +0x20
};

// guess: global system instance names matching client.dll RVAs
extern CClientSystemWithBase10 g_ClientSystem_10a8970;
extern CClientEventListenerWithMem10 g_ClientEventListener_10abe70;
extern ClientModeShared g_ClientModeShared;
extern CClientGameSystemWithMem10 g_ClientGameSystem_10b5210;
extern CDirtySpatialPartitionEntityList g_ClientDirtySpatialList;
extern CClientEventWithUserCmd10 g_ClientEventUserCmd;
extern CPerfVisualBenchmark g_PerfVisualBenchmark;
extern CClientGameSystem108 g_ClientGameSystem_10bf750;

// client.dll:0xc714c0 (46 B)
void __cdecl AtexitDestroyClientSystem_10a8970() { g_ClientSystem_10a8970.~CClientSystemWithBase10(); }
// client.dll:0xc73dd0 (151 B)
void __cdecl AtexitDestroyClientEventListener_10abe70() { g_ClientEventListener_10abe70.~CClientEventListenerWithMem10(); }
// client.dll:0xc76a70 (167 B)
void __cdecl AtexitDestroyClientModeShared() { g_ClientModeShared.~ClientModeShared(); }
// client.dll:0xc7c2f0 (96 B)
void __cdecl AtexitDestroyClientGameSystem_10b5210() { g_ClientGameSystem_10b5210.~CClientGameSystemWithMem10(); }
// client.dll:0xc7f2f0 (61 B)
void __cdecl AtexitDestroyClientDirtySpatialList() { g_ClientDirtySpatialList.~CDirtySpatialPartitionEntityList(); }
// client.dll:0xc800c0 (104 B)
void __cdecl AtexitDestroyClientEventUserCmd() { g_ClientEventUserCmd.~CClientEventWithUserCmd10(); }
// client.dll:0xc80a60 (151 B)
void __cdecl AtexitDestroyPerfVisualBenchmark() { g_PerfVisualBenchmark.~CPerfVisualBenchmark(); }
// client.dll:0xc81dd0 (108 B)
void __cdecl AtexitDestroyClientGameSystem_10bf750() { g_ClientGameSystem_10bf750.~CClientGameSystem108(); }
