// src: RTTI (.?AVCDACClientSimulation@@ in client.dll;
//      str "Base_CmdKeyValues" @ 0xd6e020, str "remotedac" @ 0xe37e88;
//      imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 CDACClientSimulation method (1 RVA in client.dll, +438 B):
//   InitMatch (0x66b110, 438 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/dac_client_simulation.h"
#include "../../include/source2/tier0_memalloc.h"

struct DACSimSubSystem_t {
    uint8_t m_OpaqueHead[0x78]; // +0x00..+0x78 // RULE-EXCEPTION: filler-member, opaque subsystem header before m_bFlag78 (+0x78)
    bool m_bFlag78;             // +0x78
};
static_assert(offsetof(DACSimSubSystem_t, m_bFlag78) == 0x78, "DACSimSubSystem_t::m_bFlag78");

struct SimStdString_t {
    union {
        char m_szInline[16];
        char* m_pPtr;
    };
    uint64_t m_nSize;
    uint64_t m_nCapacity;

    const char* c_str() const { return (m_nCapacity < 16u) ? m_szInline : m_pPtr; }
};
static_assert(offsetof(SimStdString_t, m_nSize) == 0x10, "SimStdString_t::m_nSize");
static_assert(offsetof(SimStdString_t, m_nCapacity) == 0x18, "SimStdString_t::m_nCapacity");

struct SimKeyValues {
    static void* operator new(size_t nSize);               // src: client.dll:0xbfc8e0
    explicit SimKeyValues(const char* pszSetName);         // src: client.dll:0xbfc780
    bool ReadAsBinary(void* pBuf);                         // src: client.dll:0xc01c40
    int32_t GetInt(const char* pszKey, int32_t nDefault);  // src: client.dll:0xbfdd10

    uint8_t m_OpaqueBody[0x14]; // RULE-EXCEPTION: filler-member, opaque KeyValues body (sizeof 0x14)
};
static_assert(sizeof(SimKeyValues) == 0x14, "SimKeyValues size");

struct SimCmdKeyValuesMsg_t {
    uint8_t m_OpaqueHead[0x40];  // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque protobuf message prefix before m_pRawData (+0x40)
    SimStdString_t* m_pRawData;  // +0x40
    uint8_t m_OpaqueMid[0x28];   // +0x48..+0x70 // RULE-EXCEPTION: filler-member, opaque message fields before m_pParsedKV (+0x70)
    SimKeyValues* m_pParsedKV;   // +0x70
};
static_assert(offsetof(SimCmdKeyValuesMsg_t, m_pRawData) == 0x40, "m_pRawData offset");
static_assert(offsetof(SimCmdKeyValuesMsg_t, m_pParsedKV) == 0x70, "m_pParsedKV offset");

struct SimUtlBuffer {
    void* m_pMemory;             // +0x00
    int32_t m_nAllocationCount;  // +0x08
    int32_t m_nGrowSize;         // +0x0c
    uint8_t m_OpaqueBuf[0x30];   // +0x10..+0x40 // RULE-EXCEPTION: filler-member, opaque CUtlBuffer state (sizeof 0x40)

    SimUtlBuffer(int32_t nGrowSize, int32_t nInitSize, int32_t nFlags); // src: client.dll:0xc10180
    void Put(const void* pSrc, int32_t nSize);                          // src: client.dll:0xc11790

    ~SimUtlBuffer() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(SimUtlBuffer) == 0x40, "SimUtlBuffer size");

struct DACMessageBus_t {
    void RegisterListener(int32_t nMessageType, IGameNetBufferHandler* pListener); // src: client.dll:0x6bf740
};

struct CDACSimHelpers {
    static DACSimSubSystem_t* GetSimSubSystem(int32_t nIndex); // src: client.dll:0x638e30
    static DACMessageBus_t* GetDACMessageBus();                // src: client.dll:0x6be050
};

// client.dll:0x66b110 (438 B)
void CDACClientSimulation::InitMatch(void** ppNetMsg) {
    CDACSimHelpers::GetSimSubSystem(-1)->m_bFlag78 = false;
    SimCmdKeyValuesMsg_t* pMsg = static_cast<SimCmdKeyValuesMsg_t*>(*ppNetMsg);
    SimKeyValues* pKV = pMsg->m_pParsedKV;
    if (!pKV) {
        SimUtlBuffer buf(0, 0, 0);
        buf.Put(pMsg->m_pRawData->c_str(), static_cast<int32_t>(pMsg->m_pRawData->m_nSize));
        SimKeyValues* pNewKV = new SimKeyValues("Base_CmdKeyValues");
        pMsg->m_pParsedKV = pNewKV;
        pNewKV->ReadAsBinary(&buf);
        pKV = pMsg->m_pParsedKV;
    }
    m_nRemoteDAC = pKV->GetInt("remotedac", 0);
    IGameNetBufferHandler* pListener = static_cast<IGameNetBufferHandler*>(this);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(0, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(1, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(9, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(2, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(3, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(5, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(6, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(7, pListener);
    CDACSimHelpers::GetDACMessageBus()->RegisterListener(8, pListener);
}
