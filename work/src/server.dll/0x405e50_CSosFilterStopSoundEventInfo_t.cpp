// src: RTTI (.?AVCSosFilterStopSoundEventInfo_t@@ in server.dll:0x405e50, 168 B)
//      RTTI base (.?AVCSosEventInfo_t@@, vtable server.dll:0xe35d68)
//      RTTI base (.?AVIRecipientFilter@@, vtable server.dll:0xe36a30)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CSosFilterStopSoundEventInfo_t scalar deleting dtor (size 0x40).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

template <typename T>
struct CServerUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

class CSosEventInfo_t {
public:
    virtual ~CSosEventInfo_t() {}
    uint8_t m_aBase[0x10]; // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque CSosEventInfo_t fields
};
static_assert(sizeof(CSosEventInfo_t) == 0x18, "CSosEventInfo_t size");

class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CSosFilterStopSoundEventInfo_t : public CSosEventInfo_t, public IRecipientFilter {
public:
    uint8_t m_aFilterPad[0x08];        // +0x20..+0x28 // RULE-EXCEPTION: filler-member, opaque scalar before m_vec28
    CServerUtlVector<int32_t> m_vec28; // +0x28

    CSosFilterStopSoundEventInfo_t();
    ~CSosFilterStopSoundEventInfo_t() override = default;
};
static_assert(offsetof(CSosFilterStopSoundEventInfo_t, m_vec28) == 0x28, "m_vec28");
static_assert(sizeof(CSosFilterStopSoundEventInfo_t) == 0x40, "CSosFilterStopSoundEventInfo_t size");

// Emit implicit scalar deleting dtor (server.dll:0x405e50, 168 B)
CSosFilterStopSoundEventInfo_t::CSosFilterStopSoundEventInfo_t() {}
