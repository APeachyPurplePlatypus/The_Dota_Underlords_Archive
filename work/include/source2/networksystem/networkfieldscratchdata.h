#pragma once
// src: str "C:\buildworker\dac_rel_win64\build\src\public\networksystem\networkfieldscratchdata.h" (Init, line 36);
//      RTTI CNetworkFieldScratchData : INetworkFieldScratchData (server.dll vtable 0xc6c038, base vtable 0xc6bd68;
//      client.dll vtable 0xcaa6d8, 5 slots: 0xa4baf0 destructor, 0xa56100 Init, 0xa4d330 Alloc, 0xa58fb0, 0x2c78f0);
//      mac552 __PRETTY_FUNCTION__ "virtual void CNetworkFieldScratchData::Init(uint32, LoggingChannelID_t)",
//      "virtual void *CNetworkFieldScratchData::Alloc(uint32)".
// Copied from the per-module headers work/src/{server,client}.dll/include/CNetworkFieldScratchData.h (same layout),
// with the virtual destructor declared so that the scalar deleting destructor can be built (i6b) and the virtual
// methods with their real signatures (xp1).
#include "../tier1/memstack.h"
#include "../tier1/utlvector.h"

#ifndef LOGGING_CHANNEL_ID_T_DEFINED
#define LOGGING_CHANNEL_ID_T_DEFINED
typedef int LoggingChannelID_t; // public Source 2 tier0/logging.h
#endif

// guess: that the four methods are declared (pure) on the interface; the slot order is the binary's.
class INetworkFieldScratchData { // src: RTTI INetworkFieldScratchData (server.dll 0xb1d860 base vtable store)
public:
    virtual ~INetworkFieldScratchData() {}                                    // slot 0
    virtual void Init(uint32_t nBufferSize, LoggingChannelID_t nChannel) = 0; // slot 1
    virtual void* Alloc(uint32_t nBytes) = 0;                                 // slot 2
    virtual void Unk_3() = 0;                                                 // slot 3: client.dll:0xa58fb0 walks the stacks from the last one down
    virtual void Unk_4() = 0;                                                 // slot 4: client.dll:0x2c78f0
};

class CNetworkFieldScratchData : public INetworkFieldScratchData { // src: RTTI, sizeof 0x28 (server.dll 0xb1d83b delete size)
public:
    virtual ~CNetworkFieldScratchData(); // src: server.dll:0xb1d730 / client.dll:0xa4baf0 (scalar deleting destructor)
    void Init(uint32_t nBufferSize, LoggingChannelID_t nChannel) override; // src: server.dll:0xb28620, client.dll:0xa56100
    void* Alloc(uint32_t nBytes) override;                                 // src: client.dll:0xa4d330
    void Unk_3() override;
    void Unk_4() override;

    CUtlVector<CMemoryStack*> m_MemoryStacks; // +0x08 src: str "CNetworkFieldScratchData.m_MemoryStacks[ 0 ]"
    uint32_t m_nBufferSize;                   // +0x20 src: str "Init failed on buffer of %u bytes."
    LoggingChannelID_t m_nLoggingChannel;     // +0x24 guess: name; stored from Init's second argument (was the guess m_nStackCount)
};
static_assert(sizeof(CNetworkFieldScratchData) == 0x28, "CNetworkFieldScratchData size (server.dll 0xb1d83b)");
