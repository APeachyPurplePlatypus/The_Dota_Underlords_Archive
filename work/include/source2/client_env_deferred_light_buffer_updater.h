#pragma once
// src: RTTI (.?AVCEnvDeferredLightBufferUpdater@@ in client.dll:0x5c8a90)
// Canonical Source 2 CEnvDeferredLightBufferUpdater header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IDeferredLightUploadContext {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void UploadBuffer(void* pBuffer, const void* pData, uint32_t nBytes); // slot 32 (+0x100)
};

struct CDeferredLightGpuEntry {
    float m_flLightConstants[40]; // +0x00..+0xa0 (10 float4 GPU light constant vectors)
};
static_assert(sizeof(CDeferredLightGpuEntry) == 0xa0, "CDeferredLightGpuEntry size");

class CEnvDeferredLightBufferUpdater {
public:
    uint64_t m_nReserved00;                 // +0x00
    void* m_pGpuBuffer;                     // +0x08
    int32_t m_nUploadedCount;               // +0x10
    uint32_t m_nHeaderReserved14;           // +0x14
    uint32_t m_nHeaderReserved18;           // +0x18
    uint32_t m_nHeaderReserved1C;           // +0x1c
    CDeferredLightGpuEntry m_Entries[0x100]; // +0x20..+0xa020
    int32_t m_nLightCount;                  // +0xa020

    void UpdateBuffer(void* pUnused, IDeferredLightUploadContext* pCtx); // src: client.dll:0x5c8a90
};
static_assert(offsetof(CEnvDeferredLightBufferUpdater, m_pGpuBuffer) == 0x08, "CEnvDeferredLightBufferUpdater::m_pGpuBuffer");
static_assert(offsetof(CEnvDeferredLightBufferUpdater, m_nUploadedCount) == 0x10, "CEnvDeferredLightBufferUpdater::m_nUploadedCount");
static_assert(offsetof(CEnvDeferredLightBufferUpdater, m_Entries) == 0x20, "CEnvDeferredLightBufferUpdater::m_Entries");
static_assert(offsetof(CEnvDeferredLightBufferUpdater, m_nLightCount) == 0xa020, "CEnvDeferredLightBufferUpdater::m_nLightCount");
