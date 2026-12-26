// src: RTTI (.?AVCBaseRecipeComponent@CEconTool_ItemDynamicRecipe@@ in client.dll:0x91b160, 166 B)
//      imp tier0.dll!g_pMemAlloc, client.dll:0x922d40 (subobject +0x48)
// Canonical Source 2 CEconTool_ItemDynamicRecipe::CBaseRecipeComponent scalar deleting dtor (size 0x68).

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
struct CClientUtlMemory {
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

    ~CClientUtlMemory() { Purge(); }
};

template <typename T>
struct CClientUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_nAlign04;          // +0x04
    CClientUtlMemory<T> m_Memory; // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

struct CRecipeSub48 {
    uint8_t m_aData[0x20]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x922d40
    ~CRecipeSub48(); // src: client.dll:0x922d40
};

class CEconTool_ItemDynamicRecipe {
public:
    class CBaseRecipeComponent {
    public:
        virtual ~CBaseRecipeComponent();
        uint8_t m_aFields08[0x10];         // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar fields before vector (+0x18)
        CClientUtlVector<int32_t> m_vec18; // +0x18
        uint8_t m_aMid30[0x18];            // +0x30..+0x48 // RULE-EXCEPTION: filler-member, opaque scalar fields before +0x48
        CRecipeSub48 m_Sub48;              // +0x48
    };
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_vec18) == 0x18, "m_vec18");
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_Sub48) == 0x48, "m_Sub48");
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent) == 0x68, "CBaseRecipeComponent size");

// client.dll:0x91b160 (166 B)
CEconTool_ItemDynamicRecipe::CBaseRecipeComponent::~CBaseRecipeComponent() {}
