// src: RTTI .?AV?$CProtoBufMsg@VCMsgClientWelcome@@@GCSDK@@ (vtable server.dll:0xc6ff50, client.dll:0xcb4090),
//      .?AV?$CProtoBufMsgMemoryPool@VCMsgClientWelcome@@@GCSDK@@ (vtable server.dll:0xc70ed8);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (line 0x161);
//      disasm server.dll:0xb42540..0xb42697 (343 B, 5 CHAININFO chunks),
//             client.dll:0xa8a6b0..0xa8a807 (343 B twin).
#include "source2/gcsdk_mempool_ctor.h"
#include "gcsdk_gcmessages.pb.h"

struct IMsgNetPacket;

namespace GCSDK {

class CProtoBufMsgBase {
public:
    CProtoBufMsgBase();
    virtual ~CProtoBufMsgBase();
    virtual google::protobuf::Message* GetGenericBody() const;
    bool InitFromPacket(IMsgNetPacket* pNetPacket);

    void* m_pHdr;      // +0x08
    void* m_pHdrRef;   // +0x10
    uint32_t m_eMsg;   // +0x18
};

static_assert(sizeof(CProtoBufMsgBase) == 0x20, "CProtoBufMsgBase size mismatch");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    explicit CProtoBufMsg(IMsgNetPacket* pNetPacket) : CProtoBufMsgBase(), m_pBody(nullptr) {
        if (!s_bPoolInit) {
            g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
            if (!s_bPoolInit) {
                CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
                s_pPool = pPool;
                GetProtoBufPoolMgr()->RegisterPool(pPool);
                s_bPoolInit = true;
            }
            g_ProtoBufPoolMutex.Unlock();
        }
        m_pBody = static_cast<PB_OBJECT_TYPE*>(static_cast<void*>(s_pPool->Alloc()));
        InitFromPacket(pNetPacket);
    }

    ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody)));
            m_pBody = nullptr;
        }
    }

    google::protobuf::Message* GetGenericBody() const override {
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

// Explicit instantiation emits CProtoBufMsg<CMsgClientWelcome>::CProtoBufMsg(IMsgNetPacket*)
// server.dll:0xb42540 / client.dll:0xa8a6b0 (343 B x2)
template class CProtoBufMsg<CMsgClientWelcome>;

} // namespace GCSDK
