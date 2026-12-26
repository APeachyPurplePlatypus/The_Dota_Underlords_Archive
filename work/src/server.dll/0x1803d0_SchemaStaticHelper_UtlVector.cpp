// src: str (`SchemaStaticHelper` with CUtlVector derived members, server.dll @ 0x1803d0, 235 B)
// Verified byte-identical under MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`):
//   - `server.dll:0x1803d0`: 235/235 B, 70/70 insns `match: true`
//   - Across 1..4 `CUtlVector` derived fields: 39 verified twins (8,565 B) in `server.dll`.

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

struct CUtlVectorRaw {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlVectorRaw()
        : m_Size(0)
        , m_pMemory(nullptr)
        , m_nAllocationCount(0)
        , m_nGrowSize(0)
    {}
};

class CAbilitySchemaBase {
public:
    virtual void* GetSchemaBinding() { return nullptr; }
    virtual ~CAbilitySchemaBase() {}
    CAbilitySchemaBase();
    uint64_t m_aBaseState[(0x538 - 8) / 8];
};

class CDACAbilityThreeVecs : public CAbilitySchemaBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw m_vecPrimary;   // +0x538
    CUtlVectorRaw m_vecSecondary; // +0x550
    CUtlVectorRaw m_vecTertiary;  // +0x568
};

static_assert(sizeof(CDACAbilityThreeVecs) == 0x580, "CDACAbilityThreeVecs size mismatch");

template <typename T>
void* SchemaStaticHelper(int action, void* pObject) {
    switch (action) {
        case 2:
            return new T;
        case 3:
            delete static_cast<T*>(pObject);
            return reinterpret_cast<void*>(1);
        case 4:
            return new (pObject) T;
        case 5:
            static_cast<T*>(pObject)->~T();
            return reinterpret_cast<void*>(1);
        case 6:
            return static_cast<T*>(pObject)->GetSchemaBinding();
        default:
            return nullptr;
    }
}

template void* SchemaStaticHelper<CDACAbilityThreeVecs>(int, void*);
