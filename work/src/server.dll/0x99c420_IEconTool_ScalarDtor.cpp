// Compiler: MSVC 14.29 (--toolset 14.29 or 14.29.30037, /Ob3; the 14.16 toolset leaves the CUtlVector dtor out of line)
// src: RTTI IEconTool scalar deleting destructor (server.dll:0x99c420; vtable 0xf98a18)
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
struct CUtlMemoryRaw {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) { g_pMemAlloc->Free(m_pMemory); m_pMemory = nullptr; }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemoryRaw() { Purge(); }
};
struct CUtlVectorRaw {
    int32_t m_Size;
    CUtlMemoryRaw m_Memory;
    ~CUtlVectorRaw() { m_Size = 0; m_Memory.Purge(); }
};
class IEconTool {
public:
    virtual ~IEconTool() {}
    uint8_t m_aData[0x20];
    CUtlVectorRaw m_Vec;
    uint64_t m_nPad;
};
static_assert(sizeof(IEconTool) == 0x48, "size");
IEconTool g_Tool;
