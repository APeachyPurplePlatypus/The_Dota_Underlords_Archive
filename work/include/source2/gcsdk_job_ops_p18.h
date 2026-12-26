#pragma once
// src: RTTI (.?AVCJob@GCSDK@@ [vt client:0xcb3748 slots 1,2,4,5 = 0xa8a0b0, 0xa8a020, 0xa8a130, 0xa89fd0;
//            server slots 1,2,4,5 = 0xb41f40, 0xb41eb0, 0xb41fc0, 0xb41e60]);
//      imp:tier0.dll!V_snprintf;
//      str "UnknownMsg%d", "NetMsg: %s", "NetMsg: Unknown %d".
// Phase 18 Milestone 2 standalone GCSDK CJob virtual slot header
// (derives directly from frozen ::CJob in gcsdk_job.h read-only; zero frozen-header edits, zero opaque filler).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/gcsdk_job.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

namespace GCSDK {

struct CJobMsgNameTable {
    bool Lookup(int32_t nMsg, const char** ppOut, int nMax); // src: client.dll:0xaa1270, server.dll:0xb5c300
};
extern CJobMsgNameTable g_JobMsgNameTable;

struct CJobYieldDescBuf {
    void Format(const char* pszFmt, ...); // src: client.dll:0x224e10
    char m_szData[256];
};
extern CJobYieldDescBuf g_JobYieldDescBuf;

struct CJobNetPacketCheck {
    virtual void v00();
    virtual void v01();
    virtual bool CheckType(int nType); // slot 2 (+0x10)
};

extern void JobMgr_HandleNetPacket(CJobMgr* pMgr, CJobNetPacketCheck* pPkt); // src: client.dll:0xaa3f50
extern const char* CoJob_GetYieldDesc(const ::CJob* pJob);                   // src: client.dll:0xbfbb40

// Inherits frozen ::CJob (sizeof 0x130: m_ePauseReason +0x1c, m_nRefCount +0x30, m_pJobMgr +0x128).
class CJobVirtualOps : public ::CJob {
public:
    virtual const char* GetYieldDesc();                                      // slot 1 (+0x08): client:0xa8a0b0, server:0xb41f40 (121 B)
    virtual const char* GetWaitMsgDesc(int* pOutType, char* pBuf, int nLen); // slot 2 (+0x10): client:0xa8a020, server:0xb41eb0 (131 B)
    virtual void v03();                                                      // slot 3 (+0x18)
    virtual uint64_t GetYieldData();                                         // slot 4 (+0x20): client:0xa8a130, server:0xb41fc0 (30 B, exact-refs)
    virtual bool OnNetPacket(CJobNetPacketCheck* pPkt);                      // slot 5 (+0x28): client:0xa89fd0, server:0xb41e60 (73 B)
    virtual void v07();
    virtual void v08();
    virtual uint32_t GetYieldTargetID();                                     // slot 9 (+0x48)
};
static_assert(sizeof(CJobVirtualOps) == 0x130, "CJobVirtualOps size");

} // namespace GCSDK
