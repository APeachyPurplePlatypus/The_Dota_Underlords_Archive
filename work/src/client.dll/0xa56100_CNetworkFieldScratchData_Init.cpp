// src: str "CNetworkFieldScratchData::Init" / "CNetworkFieldScratchData::Alloc" /
//      "CNetworkFieldScratchData.m_MemoryStacks[ 0 ]" / "CNetworkFieldScratchData.m_MemoryStacks[ %d ]";
//      mac552 __PRETTY_FUNCTION__ "virtual void CNetworkFieldScratchData::Init(uint32, LoggingChannelID_t)",
//      "virtual void *CNetworkFieldScratchData::Alloc(uint32)"
// client.dll:0xa56100 / server.dll:0xb28620 (vtable slot 1, Init);
// client.dll:0xa4d330 / server.dll:0xb1f250 (vtable slot 2, Alloc).
// Canonical recipe: area=engine (14.29.30148, --profile valve, /Ob3 /fp:fast).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/networksystem/networkfieldscratchdata.h"
#include "../../include/source2/tier1/fmtstr.h"

extern "C" {
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
__declspec(dllimport) const char* V_PrettifyMem(float value, int digitsafterdecimal, bool usebinaryonek);
}

#define NETWORKSYSTEM_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\networksystem\\"

void CNetworkFieldScratchData::Init(uint32_t nBufferSize, LoggingChannelID_t nChannel) {
    m_nLoggingChannel = nChannel;
    m_nBufferSize = nBufferSize;
    CMemoryStack* pStack = new CMemoryStack;
    if (pStack->Init("CNetworkFieldScratchData.m_MemoryStacks[ 0 ]", m_nBufferSize, 0x1000, 0x1000, 16)) {
        m_MemoryStacks.AddToTail(pStack);
    } else {
        UTL_ERROR(NETWORKSYSTEM_PATH "networkfieldscratchdata.h", 36, "CNetworkFieldScratchData::Init",
                  "CNetworkFieldScratchData::Init failed on buffer of %u bytes.", m_nBufferSize);
    }
}

void* CNetworkFieldScratchData::Alloc(uint32_t nBytes) {
    int nLastStack = m_MemoryStacks.Count() - 1;
    CMemoryStack* pStack = m_MemoryStacks[nLastStack];
    if (nBytes && static_cast<uint32_t>(pStack->m_pNextAlloc - pStack->m_pBase) + AlignValue(nBytes, pStack->m_alignment) > pStack->m_maxSize) {
        pStack = new CMemoryStack;
        uint32_t nNewSize = AlignValue(nBytes, 16u);
        if (m_nBufferSize > nNewSize) {
            nNewSize = m_nBufferSize;
        }
        CFmtStr strName("CNetworkFieldScratchData.m_MemoryStacks[ %d ]", nLastStack);
        if (LoggingSystem_IsChannelEnabled(m_nLoggingChannel, LS_MESSAGE)) {
            LoggingSystem_Log(m_nLoggingChannel, LS_MESSAGE,
                              "CNetworkFieldScratchData::Alloc created buffer %s of size %s\n",
                              strName.Get(), V_PrettifyMem(static_cast<float>(nNewSize), 2, true));
        }
        if (pStack->Init(strName.Get(), nNewSize, 0x1000, 0x1000, 16)) {
            m_MemoryStacks.AddToTail(pStack);
        } else {
            UTL_ERROR(NETWORKSYSTEM_PATH "networkfieldscratchdata.h", 58, "CNetworkFieldScratchData::Alloc",
                      "CNetworkFieldScratchData::Alloc, failed to add new CMemoryStack at slot %d of size %u bytes.",
                      nLastStack, nNewSize);
        }
    }
    return pStack->Alloc(nBytes);
}
