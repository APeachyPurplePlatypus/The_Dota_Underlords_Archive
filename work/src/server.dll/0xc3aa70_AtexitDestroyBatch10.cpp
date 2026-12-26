// src: Batch 10 atexit destructors in server.dll (13 RVAs / 1,641 B, tier1 domain >= 0xb0fe80):
//      - 4 protobuf MessageLite dtors (0xc3aa70 CMsgClientConnectionStarted_GameManager,
//        0xc3c500 CMsgMatchSignoutData_PerformanceStats, 0xc48640 CMsgTEFizz,
//        0xc3c390 CMsgServerToGCMatchSignoutPermission);
//      - 9 CAutoGameSystem / CGameEventListener dtors (0xc3b5a0 CInventoryManager,
//        0xc3d590 CCustomGameEventManager, 0xc3e040, 0xc41800 CResponseQueueManager,
//        0xc41bc0, 0xc42590 CDirtySpatialPartitionEntityList,
//        0xc434a0 CUserCmd holder, 0xc435e0, 0xc44cc0 CPostProcessSystem).
//      (0xc41d70 skipped — already matched.)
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
    void ClearFallback(); // src: server.dll:0xad3390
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

struct CBaseTempEntityListenerList {
    uint64_t m_aFields[8];
    void Shutdown(); // src: server.dll:0x0b46f0
    ~CBaseTempEntityListenerList() { Shutdown(); }
};

class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CBaseTempEntityListenerList m_listeners; // +0x08..+0x48
};
static_assert(sizeof(CBaseTempEntity) == 0x48, "CBaseTempEntity size");

// src: RTTI .?AVCMsgClientConnectionStarted_GameManager@@
class CMsgClientConnectionStarted_GameManager : public google::protobuf::Message {
public:
    ~CMsgClientConnectionStarted_GameManager() override {}
    google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
};

// src: RTTI .?AVCMsgMatchSignoutData_PerformanceStats@@
class CMsgMatchSignoutData_PerformanceStats : public google::protobuf::Message {
public:
    ~CMsgMatchSignoutData_PerformanceStats() override {}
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

// src: RTTI .?AVCMsgServerToGCMatchSignoutPermission@@
class CMsgServerToGCMatchSignoutPermission : public google::protobuf::Message {
public:
    ~CMsgServerToGCMatchSignoutPermission() override {}
    google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
};
struct CSignoutPermField00 {
    uint64_t m_nVal;
    ~CSignoutPermField00(); // src: server.dll:0x2817e0
};
struct CSignoutPermField30 {
    uint64_t m_nVal;
    ~CSignoutPermField30(); // src: server.dll:0x1f41b0
};
struct CSignoutPermField60 {
    uint64_t m_nVal;
    ~CSignoutPermField60(); // src: server.dll:0x575d20
};
struct CSignoutPermFieldE0 {
    uint64_t m_nVal;
    ~CSignoutPermFieldE0(); // src: server.dll:0x57ba30
};

struct CSignoutPermissionEntry {
    CSignoutPermField00 m_f00; // +0x00
    uint64_t m_f08; uint64_t m_f10; uint64_t m_f18; uint64_t m_f20; uint64_t m_f28;
    CSignoutPermField30 m_f30; // +0x30
    uint64_t m_f38; uint64_t m_f40; uint64_t m_f48; uint64_t m_f50; uint64_t m_f58;
    CSignoutPermField60 m_f60; // +0x60
    uint64_t m_f68; uint64_t m_f70; uint64_t m_f78; uint64_t m_f80; uint64_t m_f88;
    uint64_t m_f90; uint64_t m_f98; uint64_t m_fA0; uint64_t m_fA8;
    CMsgServerToGCMatchSignoutPermission m_msg; // +0xb0 (MessageLite base)
    uint64_t m_fC0; uint64_t m_fC8; uint64_t m_fD0; uint64_t m_fD8;
    CSignoutPermFieldE0 m_fE0; // +0xe0
};

// guess: global protobuf names from their .data RVAs
extern CMsgClientConnectionStarted_GameManager g_MsgClientConnectionStarted_GameManager;
extern CMsgMatchSignoutData_PerformanceStats g_MsgMatchSignoutData_PerformanceStats;
extern CBaseTempEntityFizz g_TEFizz;
extern CSignoutPermissionEntry g_MsgServerToGCMatchSignoutPermission;

// server.dll:0xc3aa70 (106 B)
void __cdecl AtexitDestroyMsgGameManager() { g_MsgClientConnectionStarted_GameManager.~CMsgClientConnectionStarted_GameManager(); }
// server.dll:0xc3c500 (106 B)
void __cdecl AtexitDestroyMsgPerformanceStats() { g_MsgMatchSignoutData_PerformanceStats.~CMsgMatchSignoutData_PerformanceStats(); }
// server.dll:0xc48640 (131 B)
void __cdecl AtexitDestroyTEFizz() { g_TEFizz.~CBaseTempEntityFizz(); }
// server.dll:0xc3c390 (153 B)
void __cdecl AtexitDestroyMsgSignoutPermission() { g_MsgServerToGCMatchSignoutPermission.~CSignoutPermissionEntry(); }

// ---- Tier1 helpers ----
struct CServerPurgedVectorRaw10 {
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

    ~CServerPurgedVectorRaw10() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

struct CServerUtlMemoryRaw10 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CServerUtlMemoryRaw10() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CServerLinkedListNode16_10 {
    uint64_t m_Element;  // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
};

struct CServerUtlLinkedList16_10 {
    CServerLinkedListNode16_10* m_pMemory; // +0x00
    int32_t m_nAllocationCount;            // +0x08
    int32_t m_nGrowSize;                   // +0x0c
    uint16_t m_Head;                       // +0x10
    uint16_t m_Tail;                       // +0x12
    uint16_t m_FirstFree;                  // +0x14
    uint16_t m_ElementCount;               // +0x16
    uint16_t m_NumAlloc;                   // +0x18
    uint16_t m_LastAlloc;                  // +0x1a

    void RemoveAll() {
        if (m_LastAlloc == 0xffff) {
            return;
        }
        uint16_t i = m_Head;
        uint16_t next;
        while (i != 0xffff) {
            next = m_pMemory[i].m_Next;
            CServerLinkedListNode16_10& internalElem = m_pMemory[i];
            internalElem.m_Previous = i;
            internalElem.m_Next = next == 0xffff ? m_FirstFree : next;
            i = next;
        }
        if (m_Head != 0xffff) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_ElementCount = 0;
    }

    ~CServerUtlLinkedList16_10() {
        RemoveAll();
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
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered; // +0x08
};

// ---- 10 CAutoGameSystem / CGameEventListener dtors ----
void ServerCleanup_be8da0(void* pObj); // src: server.dll:0xbe8da0
void ServerCleanup_09a860(void* pObj); // src: server.dll:0x09a860
void ServerCleanup_7b2510(void* pObj); // src: server.dll:0x7b2510
void ServerCleanup_813510(void* pObj); // src: server.dll:0x813510
void ServerCleanup_813640(void* pObj); // src: server.dll:0x813640
void ServerCleanup_bdd1b0(void* pObj); // src: server.dll:0xbdd1b0

// server.dll:0xc3b5a0 (151 B) CInventoryManager
class CInventoryManager : public CAutoGameSystem {
public:
    virtual ~CInventoryManager() {}
    CServerPurgedVectorRaw10 m_vecItems; // +0x10
};

// server.dll:0xc3d590 (163 B) CCustomGameEventManager
struct CCustomEventMember {
    uint64_t m_nNext;
    ~CCustomEventMember() { ServerCleanup_be8da0(this); }
};
class CCustomGameEventManager : public CAutoGameSystem {
public:
    virtual ~CCustomGameEventManager() {}
    uint64_t m_nField10;
    CServerPurgedVectorRaw10 m_vec; // +0x18..+0x30
    CCustomEventMember m_member;    // +0x30
};

// server.dll:0xc3e040 (151 B) CGameEventListener + CUtlMemory + cleanup
struct CEventMemMember10 {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CServerUtlMemoryRaw10 m_mem; // +0x08..+0x18
    ~CEventMemMember10() { ServerCleanup_09a860(this); }
};
class CEventListenerWithMem10 : public CGameEventListener {
public:
    CEventMemMember10 m_member; // +0x10
};

// server.dll:0xc41800 (65 B) CResponseQueueManager
class CResponseQueueManager : public CAutoGameSystem {
public:
    virtual ~CResponseQueueManager() {
        if (m_pQueue) {
            ServerCleanup_7b2510(m_pQueue);
            m_pQueue = nullptr;
        }
    }
    uint64_t m_nField10; // +0x10
    void* m_pQueue;      // +0x18
};

// server.dll:0xc41bc0 (96 B)
class CGameSystemWithMem10 : public CAutoGameSystem {
public:
    uint64_t m_nField10;        // +0x10
    CEventMemMember10 m_member; // +0x18
};

// server.dll:0xc41d70 (220 B)
class CGameSystemWithList16_10 : public CAutoGameSystem {
public:
    uint64_t m_nField10;
    CServerUtlLinkedList16_10 m_list; // +0x18
};

// server.dll:0xc42590 (61 B) CDirtySpatialPartitionEntityList
struct CDirtySpatialInner10 {
    uint64_t m_nVal;
    ~CDirtySpatialInner10() { ServerCleanup_813640(this); }
};
struct CDirtySpatialOuter10 {
    CDirtySpatialInner10 m_inner;
    ~CDirtySpatialOuter10() { ServerCleanup_813510(this); }
};
class CDirtySpatialPartitionEntityList : public CAutoGameSystem {
public:
    virtual ~CDirtySpatialPartitionEntityList() {}
    uint64_t m_nField10;         // +0x10
    uint64_t m_nField18;         // +0x18
    CDirtySpatialOuter10 m_outer; // +0x20
};

// server.dll:0xc434a0 (59 B) CAutoGameSystem + CUserCmd + CUtlString cleanup
struct CUserCmdStr10 {
    void* m_pData; // +0x00
    ~CUserCmdStr10() {
        if (m_pData) {
            ServerCleanup_bdd1b0(this);
        }
    }
};
class CUserCmd {
public:
    virtual ~CUserCmd() {}
};
struct CGameSystemWithUserCmd10 {
    CAutoGameSystem m_sys;
    CUserCmd m_cmd;
    CUserCmdStr10 m_str;
};

// server.dll:0xc435e0 (149 B)
struct CSystemVecMember10 {
    uint64_t m_aFields[16]; // 0x80 bytes
    ~CSystemVecMember10() { ServerCleanup_be8da0(this); }
};
class CGameSystemWithVec10 : public CAutoGameSystem {
public:
    uint64_t m_nField10;       // +0x10
    uint64_t m_nField18;       // +0x18
    CSystemVecMember10 m_first; // +0x20..+0xa0
    CServerPurgedVectorRaw10 m_vec; // +0xa0..+0xb8
};

// server.dll:0xc44cc0 (116 B) CPostProcessSystem
class CPostProcessSystem : public CAutoGameSystem, public CGameEventListener {
public:
    virtual ~CPostProcessSystem() {
        m_nHandle = -1;
    }
    int32_t m_nHandle; // +0x24
};

// guess: global system instance names matching server.dll RVAs
extern CInventoryManager g_InventoryManager;
extern CCustomGameEventManager g_CustomGameEventManager;
extern CEventListenerWithMem10 g_EventListener_11f43d0;
extern CResponseQueueManager g_ResponseQueueManager;
extern CGameSystemWithMem10 g_GameSystem_11f8260;
extern CDirtySpatialPartitionEntityList g_DirtySpatialList;
extern CGameSystemWithUserCmd10 g_GameSystemUserCmd;
extern CGameSystemWithVec10 g_GameSystem_11f8da0;
extern CPostProcessSystem g_PostProcessSystem;

// server.dll:0xc3b5a0 (151 B)
void __cdecl AtexitDestroyInventoryManager() { g_InventoryManager.~CInventoryManager(); }
// server.dll:0xc3d590 (163 B)
void __cdecl AtexitDestroyCustomGameEventManager() { g_CustomGameEventManager.~CCustomGameEventManager(); }
// server.dll:0xc3e040 (151 B)
void __cdecl AtexitDestroyEventListener_11f43d0() { g_EventListener_11f43d0.~CEventListenerWithMem10(); }
// server.dll:0xc41800 (65 B)
void __cdecl AtexitDestroyResponseQueueManager() { g_ResponseQueueManager.~CResponseQueueManager(); }
// server.dll:0xc41bc0 (96 B)
void __cdecl AtexitDestroyGameSystem_11f8260() { g_GameSystem_11f8260.~CGameSystemWithMem10(); }
// server.dll:0xc42590 (61 B)
void __cdecl AtexitDestroyDirtySpatialList() { g_DirtySpatialList.~CDirtySpatialPartitionEntityList(); }
// server.dll:0xc434a0 (59 B)
extern CUserCmd g_UserCmd_12850c0;
extern CUserCmdStr10 g_UserCmdStr_1285080;
extern CAutoGameSystem g_GameSystem_1283d90;
void __cdecl AtexitDestroyGameSystemUserCmd() {
    g_UserCmd_12850c0.~CUserCmd();
    g_UserCmdStr_1285080.~CUserCmdStr10();
    g_GameSystem_1283d90.~CAutoGameSystem();
}
// server.dll:0xc435e0 (149 B)
void __cdecl AtexitDestroyGameSystem_11f8da0() { g_GameSystem_11f8da0.~CGameSystemWithVec10(); }
// server.dll:0xc44cc0 (116 B)
void __cdecl AtexitDestroyPostProcessSystem() { g_PostProcessSystem.~CPostProcessSystem(); }
