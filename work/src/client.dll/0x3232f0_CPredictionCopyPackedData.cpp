// src: RTTI (.?AVCPredictionCopyPackedData@@ in client.dll:0x3232f0, 265 B)
//      client.dll:0x322db0, 0xbf6cc0, 0x3178e0, 0xaf4d00
// Canonical Source 2 CPredictionCopyPackedData scalar deleting dtor (size 0x98).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct PredUtlMem {
    void* m_pMemory;       // +0x00
    int32_t m_nAllocCount; // +0x08
    int32_t m_nGrowSize;   // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct PredHead {
    void* m_pData;     // +0x00 (+0x10)
    PredUtlMem m_Mem;  // +0x08 (+0x18)

    void FreeHead(); // src: client.dll:0xbf6cc0
    void FreeData(); // src: client.dll:0xaf4d00
    ~PredHead() {
        m_Mem.Purge();
        if (m_pData) {
            FreeData();
        }
    }
};

struct PredMid {
    uint8_t m_aData[0x30]; // +0x28..+0x58 // RULE-EXCEPTION: filler-member, opaque middle fields
};

struct PredUtlVector {
    int32_t m_nSize;   // +0x00 (+0x58)
    uint32_t m_nPad;   // +0x04 (+0x5c)
    PredUtlMem m_Mem;  // +0x08 (+0x60)

    ~PredUtlVector() {
        m_nSize = 0;
        m_Mem.Purge();
        m_Mem.Purge();
    }
};

struct PredTail {
    uint8_t m_aData[0x28]; // +0x70..+0x98 // RULE-EXCEPTION: filler-member, opaque tail
    ~PredTail(); // src: client.dll:0x3178e0
};

class IPredictionCopyable {
public:
    virtual ~IPredictionCopyable() {}
};

class CPredictionCopyPackedData : public IPredictionCopyable {
public:
    int32_t m_nIndex;     // +0x08
    uint32_t m_nPad0c;    // +0x0c
    PredHead m_Head;      // +0x10
    PredMid m_Mid;        // +0x28
    PredUtlVector m_Vec;  // +0x58
    PredTail m_Tail;      // +0x70

    void Cleanup(int nMode); // src: client.dll:0x322db0
    CPredictionCopyPackedData();
    ~CPredictionCopyPackedData() override {
        Cleanup(0);
        m_nIndex = -1;
        m_Head.FreeHead();
    }
};
static_assert(offsetof(CPredictionCopyPackedData, m_Head) == 0x10, "m_Head");
static_assert(offsetof(CPredictionCopyPackedData, m_Vec) == 0x58, "m_Vec");
static_assert(offsetof(CPredictionCopyPackedData, m_Tail) == 0x70, "m_Tail");
static_assert(sizeof(CPredictionCopyPackedData) == 0x98, "CPredictionCopyPackedData size");

// Emit implicit scalar deleting dtor (client.dll:0x3232f0, 265 B)
CPredictionCopyPackedData::CPredictionCopyPackedData() {}
