#pragma once
// src: RTTI (GCSDK::CGCClientProtoJob<T>::BRunFromPacket instantiated in game/engine /GL TUs:
//            server.dll + client.dll CInlineJob_* / CGCLookupAccountNameResponse / CGCToClientPollFileJob);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (Lock line 0x161, Unlock line 0x168);
//      disasm server.dll:0x36cda0..0x36cffc (604 B, 6 CHAININFO chunks).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj <stem>; PB_OBJECT_TYPE::descriptor() inlines protobuf_AssignDescriptorsOnce()
//                   from the matching generated .pb.obj via LTCG).

#include "source2/tier0_memalloc.h"
#include "source2/tier0_threadtools.h"
#include "steammessages.pb.h"

struct IMsgNetPacket;
class CUtlString;

namespace GCSDK {

// src: server.dll:0xb53290 (GetProtoBufPoolMgr), server.dll:0xb53d00 (RegisterPool)
struct CProtoBufPoolMgr {
    void RegisterPool(void* pPool);
};
CProtoBufPoolMgr* GetProtoBufPoolMgr();
extern CThreadMutex g_ProtoBufPoolMutex;

// src: RTTI .?AVCProtoBufMsgMemoryPoolBase@GCSDK@@ (server.dll:0xb52760 ctor, 0xb53040 Alloc, 0xb53260 Free)
class CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPoolBase(uint32_t unTargetLow, uint32_t unTargetHigh);
    virtual ~CProtoBufMsgMemoryPoolBase();
    virtual CUtlString GetName() = 0;

    google::protobuf::Message* Alloc();
    bool PopObject(void** ppObject);
    void Free(google::protobuf::Message* pMsg);

protected:
    virtual google::protobuf::Message* InternalAlloc() = 0;
    virtual void InternalFree(google::protobuf::Message* pMsg) = 0;

public:
    void* m_pTSQueueFreeObjects;                       // +0x08
    CInterlockedIntT<int> m_nFreeCount;                // +0x10
    CInterlockedIntT<unsigned int> m_unAllocMissCount; // +0x14
    CInterlockedIntT<unsigned int> m_unAllocCount;     // +0x18
    uint32_t m_unTargetLow;                            // +0x1c
    uint32_t m_unTargetHigh;                           // +0x20
};
static_assert(sizeof(CProtoBufMsgMemoryPoolBase) == 0x28, "CProtoBufMsgMemoryPoolBase size");

// src: RTTI .?AV?$CProtoBufMsgMemoryPool@T@@@GCSDK@@
template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    CProtoBufMsgMemoryPool()
        : CProtoBufMsgMemoryPoolBase(
              PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_soft_limit),
              PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_hard_limit)) {}

    ~CProtoBufMsgMemoryPool() override;
    CUtlString GetName() override;

protected:
    google::protobuf::Message* InternalAlloc() override;
    void InternalFree(google::protobuf::Message* pMsg) override;
};

// src: RTTI .?AVCProtoBufMsgBase@GCSDK@@ (server.dll:0xb52740 ctor, 0xb52a60 dtor, 0xb53610 BInitFromNetPacket)
class CProtoBufMsgBase {
public:
    CProtoBufMsgBase();
    virtual ~CProtoBufMsgBase();
    virtual google::protobuf::Message* GetGenericBody() const;
    bool BInitFromNetPacket(IMsgNetPacket* pPacket);

    void* m_pHdr;     // +0x08
    void* m_pHdrRef;  // +0x10
    uint32_t m_eMsg;  // +0x18
};
static_assert(sizeof(CProtoBufMsgBase) == 0x20, "CProtoBufMsgBase size");

// src: RTTI .?AV?$CProtoBufMsg@T@@@GCSDK@@
template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    CProtoBufMsg() : CProtoBufMsgBase(), m_pBody(nullptr) {}

    virtual ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody)));
            m_pBody = nullptr;
        }
    }

    virtual google::protobuf::Message* GetGenericBody() const override {
        return static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody));
    }

    PB_OBJECT_TYPE* m_pBody; // +0x20
    static bool s_bPoolInit;
    static CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* s_pPool;
};

template <typename PB_OBJECT_TYPE>
bool CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = false;

template <typename PB_OBJECT_TYPE>
CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = nullptr;

// src: RTTI GCSDK::CGCClientProtoJob<T> vtable (inherits CJob + CGCClientJob; slot 11 +0x58 = BRunFromPacket, slot 12 +0x60 = BYieldingRunJobFromMsg)
struct CJobNetPacketCheck;

class CGCClientProtoJobBase {
public:
    virtual bool AcceptsType(int type);
    virtual const char* GetYieldDesc();
    virtual const char* GetWaitMsgDesc(int* pOutType, char* pBuf, int nLen);
    virtual void OnTimeout(); // guess: slot 3
    virtual uint64_t GetYieldData();
    virtual bool OnNetPacket(CJobNetPacketCheck* pPacket);
    virtual ~CGCClientProtoJobBase();
    virtual bool BYieldingRunJob(void* context);
    virtual bool BYieldingRunJobFromPacket(IMsgNetPacket* packet);
    virtual int GetPriority();
    virtual bool BRun(void* context);
    virtual bool BRunFromPacket(IMsgNetPacket* pPacket) = 0;
};

template <typename PB_OBJECT_TYPE>
class CGCClientProtoJob : public CGCClientProtoJobBase {
public:
    // src: RTTI CInlineJob_*::BRunFromPacket (604 B, 6 CHAININFO chunks)
    virtual bool BRunFromPacket(IMsgNetPacket* pPacket) override {
        CProtoBufMsg<PB_OBJECT_TYPE> msg;
        if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
            g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
            if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
                CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
                CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = pPool;
                GetProtoBufPoolMgr()->RegisterPool(pPool);
                CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = true;
            }
            g_ProtoBufPoolMutex.Unlock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x168);
        }
        msg.m_pBody = static_cast<PB_OBJECT_TYPE*>(static_cast<void*>(CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool->Alloc()));
        if (!msg.BInitFromNetPacket(pPacket))
            return false;
        return BYieldingRunJobFromMsg(msg);
    }

    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<PB_OBJECT_TYPE>& msg) = 0;
};

} // namespace GCSDK
