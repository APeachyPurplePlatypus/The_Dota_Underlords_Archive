// Compiler: MSVC 14.29 (--toolset 14.29, /Ob3 /d2inlS400; 14.16 leaves the CUtlVector dtor out of line)
// src: RTTI CEconTool_StrangePart / CDynamicRecipeComponent* @ CEconTool_ItemDynamicRecipe scalar deleting dtors (server.dll:0x99c730, 0x99d940, 0x99d9f0, 0x99daa0)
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
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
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
class CEconTool_StrangePart : public IEconTool {
public:
    uint64_t m_nStrangeExtra;
    CUtlVectorRaw m_StrangeVec;
};
static_assert(sizeof(CEconTool_StrangePart) == 0x68, "size");
CEconTool_StrangePart g_StrangePart;

struct CRecipeCriteria { uint8_t m_aData[0x28]; ~CRecipeCriteria(); };
struct CRecipeCriteria30 { uint8_t m_aData[0x30]; ~CRecipeCriteria30(); };
#define RECIPE_COMPONENT(Name, Size) \
class Name { \
public: \
    virtual ~Name() {} \
    uint8_t m_aData[0x10]; \
    CUtlVectorRaw m_Vec; \
    uint8_t m_aGap[0x18]; \
    CRecipeCriteria m_Criteria; \
    uint8_t m_aTail[Size - 0x70]; \
}; \
static_assert(sizeof(Name) == Size, "size"); \
Name g_##Name;
RECIPE_COMPONENT(CDynamicRecipeComponentSpecificItem, 0x78)
RECIPE_COMPONENT(CDynamicRecipeComponentSpecificItemFromLootList, 0x80)
RECIPE_COMPONENT(CDynamicRecipeComponentLootList, 0x70)
