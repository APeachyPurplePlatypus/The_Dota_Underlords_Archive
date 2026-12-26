// src: engine/host/hostutils.cpp (`host.dll:0x1e6f00..0x1e71a4`, CHostUtils::UpdateFootstepSurfaceProperties, 676B, 5 chunks)
// Reconstructed Source 2 Translation Unit: CHostUtils::UpdateFootstepSurfaceProperties.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_systems.h"

struct CHostFootstepUtlBuffer {
    void* m_pMemory;        // +0x00
    int32_t m_nAlloc;       // +0x08
    int32_t m_nGrow;        // +0x0c
    uint8_t m_OpaqueTail[0x30]; // RULE-EXCEPTION: filler-member, opaque CUtlBuffer tail fields after grow flags at +0x10

    CHostFootstepUtlBuffer(int nGrowSize, int nInitSize, int nFlags); // src: host.dll:0x2a0340
    void Purge() {
        if ((m_nGrow & static_cast<int32_t>(0xC0000000u)) == 0 && m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
        }
    }
    ~CHostFootstepUtlBuffer() { Purge(); }
};
static_assert(sizeof(CHostFootstepUtlBuffer) == 0x40, "CHostFootstepUtlBuffer size");

struct CHostFootstepUtlString {
    char* m_pString; // +0x00
    CHostFootstepUtlString() : m_pString(nullptr) {}
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Purge(); // src: host.dll:0x2a20e0
    ~CHostFootstepUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};

struct CHostFootstepKV3Key {
    uint32_t m_nHash;      // +0x00
    uint32_t m_nPad;       // +0x04
    const char* m_pszName; // +0x08
};

struct CHostFootstepKV3 {
    uint64_t m_Header; // +0x00
    uint64_t m_Value;  // +0x08

    explicit CHostFootstepKV3(uint8_t eType); // src: host.dll:0x27dbe0
    ~CHostFootstepKV3();                      // src: host.dll:0x27e450
    int GetMemberCount() const;               // src: host.dll:0x27f410
    CHostFootstepKV3* GetMember(int nIdx);    // src: host.dll:0x27f440
    const char* GetMemberName(int nIdx) const; // src: host.dll:0x27f480
    CHostFootstepKV3* FindMember(const CHostFootstepKV3Key& key, int* pOutIdx); // src: host.dll:0x280cb0
};

class IHostFootstepFileSystemBase {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual bool ReadFile(const char* pFileName, const char* pPath, CHostFootstepUtlBuffer& buf,
                          int nMaxBytes, int nStartingByte, void* pfnAlloc) = 0; // +0x70 (slot 14)
};

class IHostFootstepAppSystem {
public:
    virtual void Slot00() = 0;
};

class IHostFootstepFileSystemFull : public IHostFootstepAppSystem, public IHostFootstepFileSystemBase {
};

class ISurfacePropertiesMgrHost {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0;
    virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual int GetChangeCounter() = 0; // +0x30 (slot 6)
};

extern IHostFootstepFileSystemFull* g_pFullFileSystemHost; // src: host.dll:0x3a7d88
extern uint64_t g_KV3FmtGenericHost;                       // src: host.dll:0x3a6428

static bool LoadFootstepKV3File(CHostFootstepKV3* pKV, const char* pszPath) {
    CHostFootstepUtlBuffer buf(0, 0, 1);
    if (g_pFullFileSystemHost->ReadFile(pszPath, nullptr, buf, 0, 0, nullptr)) {
        CHostFootstepUtlString err;
        if (LoadKV3FromBufferHost(pKV, &err, &buf, &g_KV3FmtGenericHost, pszPath)) {
            return true;
        }
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, 2)) {
            LoggingSystem_Log(LOG_GENERAL, 2, "Error loading %s: %s\n", pszPath, err.Get());
        }
    } else if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, 2)) {
        LoggingSystem_Log(LOG_GENERAL, 2, "Failed to open file: %s\n", pszPath);
    }
    return false;
}

void CHostUtils::UpdateFootstepSurfaceProperties(ISurfacePropertiesMgrHost* pMgr) { // src: host.dll:0x1e6f00 (676B, 5 chunks)
    int nCounter = pMgr->GetChangeCounter();
    if (m_nLastChangeCounter == nCounter) {
        return;
    }
    void** pEnd = m_ppFootstepTables + m_nFootstepTables;
    for (void** pIt = m_ppFootstepTables; pIt != pEnd; ++pIt) {
        LoadFootstepModelSurfaceProps(*pIt, nullptr, pMgr);
    }
    m_nLastChangeCounter = nCounter;
    CHostFootstepKV3 kv(1);
    if (LoadFootstepKV3File(&kv, "scripts/surfaceproperties_footsteps.txt")) {
        int nCount = kv.GetMemberCount();
        for (int i = 0; i < nCount; ++i) {
            CHostFootstepKV3* pSub = kv.GetMember(i);
            int nIdx = -1;
            CHostFootstepKV3Key key;
            key.m_nHash = 0xd9eb3521u;
            key.m_pszName = "SurfacePropertiesList";
            CHostFootstepKV3* pList = pSub->FindMember(key, &nIdx);
            if (pList) {
                bool bNotFound = false;
                void* pEntry = FindFootstepEntry(kv.GetMemberName(i), &bNotFound);
                LoadFootstepModelSurfaceProps(pEntry, pList, pMgr);
            }
        }
    }
}
