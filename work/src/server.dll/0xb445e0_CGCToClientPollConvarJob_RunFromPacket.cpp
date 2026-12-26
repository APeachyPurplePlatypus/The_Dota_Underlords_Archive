// src: RTTI CGCToClientPollConvarJob@GCSDK (GCSDK job: wrap packet in CProtoBufMsg<T>, dispatch virtual +0x60)
// src: str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (pool double-checked init, line 0x161)
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier0_threadtools.h"

struct IMsgNetPacket;
void* MemAlloc_Alloc(size_t n);                  // FUN_993470

struct CPoolMgr { void Register(void* pPool); };   // FUN_b53d00
CPoolMgr* GetPoolMgr();                            // FUN_b53290
struct CAllocHelper { char unk0[0x20]; char* m_p; };
static_assert(__builtin_offsetof(CAllocHelper, m_p) == 0x20, "layout");
CAllocHelper* GetAllocHelper();                    // FUN_60ddb0
int LookupSize(char* p, int a, int b);             // FUN_ac1900
extern int g_a0, g_a1, g_b0, g_b1;

struct CPool {
    virtual void v();
    char unk8[0x20];
    CPool(int a, int b);                           // FUN_b52760
    void* Alloc();                                 // FUN_b53040
    void  Free(void* p);                           // FUN_b53260
};
struct CPoolT : CPool {
    CPoolT() : CPool(LookupSize(GetAllocHelper()->m_p + 8, g_b0, g_b1), LookupSize(GetAllocHelper()->m_p + 8, g_a0, g_a1)) {}
    virtual void v2();
    static void* operator new(size_t n) { return MemAlloc_Alloc(n); }
};
extern CThreadMutex g_PoolMutex;
extern bool   g_bPoolInit;
extern CPool* g_pPool;

struct CMsgBase {
    CMsgBase();                                    // FUN_b52740
    virtual ~CMsgBase();                           // FUN_b52a60
    void* m_a; void* m_b; void* m_c;
};
struct CMsg : CMsgBase {
    CMsg() : CMsgBase() { m_pBody = 0; }
    virtual ~CMsg() { if (m_pBody) { g_pPool->Free(m_pBody); m_pBody = 0; } }
    bool Init(IMsgNetPacket* p);                   // FUN_b53610
    void* m_pBody;
};

struct CJobX {
    bool Run(IMsgNetPacket* pkt);
};
bool CJobX::Run(IMsgNetPacket* pkt)
{
    CMsg msg;
    if (!g_bPoolInit) {
        g_PoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
        if (!g_bPoolInit) {
            CPoolT* p = new CPoolT();
            g_pPool = p;
            GetPoolMgr()->Register(p);
            g_bPoolInit = true;
        }
        g_PoolMutex.Unlock();
    }
    msg.m_pBody = g_pPool->Alloc();
    if (!msg.Init(pkt))
        return false;
    typedef bool (*H)(CJobX*, CMsg*);
    return reinterpret_cast<H>((*reinterpret_cast<void***>(this))[0x60 / 8])(this, &msg);
}
