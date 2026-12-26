#pragma once
// src: RTTI (server.dll:0xdba6d8 .?AVCModifierFactoryDictionary@@,
//            server.dll:0xde5d18 .?AVCTalentFactoryDictionary@@);
//      imp:tier0.dll!CMemAllocSystemInitialize, imp:tier0.dll!g_pMemAlloc;
//      disasm server.dll:0x003750..0x050eb0, 0x2a4dd0, 0xbe8cd0, 0xc3b9a0, 0xc3c650.
// Reconstructed Source 2 Dota Underlords modifier & talent factory dictionaries
// and their CUtlStringMap backing store.

#include "source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) void CMemAllocSystemInitialize();

class IModifierFactory;
class ITalentFactory;

inline IMemAlloc* GetFactoryMemAlloc() {
    CMemAllocSystemInitialize();
    return g_pMemAlloc;
}

// Backing allocator matching CUtlMemory<T>(int nGrowSize, int nInitAllocationCount)
// used inside CUtlStringMap<T> in server.dll:0x003750 & 0xc3b9a0.
template <class T>
class CUtlFactoryMemory {
public:
    CUtlFactoryMemory(int nGrowSize, int nInitAllocationCount)
        : m_pMemory(nullptr)
        , m_nAllocationCount(nInitAllocationCount)
        , m_nGrowSize(nGrowSize) {
        if (m_nAllocationCount) {
            m_pMemory = static_cast<T*>(
                GetFactoryMemAlloc()->Alloc(static_cast<size_t>(static_cast<long long>(m_nAllocationCount)) * sizeof(T))
            );
        }
    }

    ~CUtlFactoryMemory() {
        Purge();
    }

    bool IsExternallyAllocated() const {
        return (m_nGrowSize < 0) || ((m_nGrowSize & 0x40000000) != 0);
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c
};

// Backing vector matching CUtlVector<T>(int nGrowSize, int nInitSize)
// used inside CUtlStringMap<T> in server.dll:0x003750 & 0xc3b9a0.
template <class T>
class CUtlFactoryVector {
public:
    CUtlFactoryVector(int nGrowSize, int nInitSize)
        : m_Size(0)
        , m_Memory(nGrowSize, nInitSize) {}

    ~CUtlFactoryVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int m_Size;                  // +0x00
    CUtlFactoryMemory<T> m_Memory; // +0x08
};

// 0x80-byte CUtlSymbolTable backing store (server.dll:0xbe8cd0 ctor / 0xbe8da0 dtor).
// Distinct type name avoids ODR clash with read-only gameeventmanager.h CUtlSymbolTable.
class CUtlFactorySymbolTable {
public:
    CUtlFactorySymbolTable(int nGrowSize, int nInitSize, bool bCaseInsensitive); // src: server.dll:0xbe8cd0
    ~CUtlFactorySymbolTable();                                                   // src: server.dll:0xbe8da0

private:
    void* m_pTreeMemory;         // +0x00
    int m_nTreeAllocCount;       // +0x08
    int m_nTreeGrowSize;         // +0x0c
    int m_nTreeRoot;             // +0x10
    int m_nTreeChunkSize;        // +0x14 (0x20)
    bool m_bTreeDirty;           // +0x18
    int64_t m_nTreeFirstFree;    // +0x20
    int64_t m_nTreeLastAlloc;    // +0x28
    int m_nIndexCount;           // +0x30
    uint32_t* m_pIndexMemory;    // +0x38
    int m_nIndexAllocCount;      // +0x40
    int m_nIndexGrowSize;        // +0x44
    void* m_pStringPoolHead;     // +0x48 (CUtlMemoryPool 0x30 B)
    void* m_pStringPoolTail;     // +0x50
    uint64_t m_nStringPoolBlock; // +0x58
    uint64_t m_nStringPoolGrow;  // +0x60
    uint64_t m_nStringPoolPeak;  // +0x68
    uint64_t m_nStringPoolAlloc; // +0x70
    bool m_bInsensitive;         // +0x78
};

static_assert(sizeof(CUtlFactorySymbolTable) == 0x80, "CUtlFactorySymbolTable size mismatch");

// Source 2 CUtlStringMap<T> (sizeof == 0x98).
template <class T>
class CUtlStringMap {
public:
    CUtlStringMap(bool bCaseInsensitive = true, int nInitSize = 32)
        : m_Vector(0, nInitSize)
        , m_SymbolTable(0, nInitSize, bCaseInsensitive) {}

    CUtlFactoryVector<T> m_Vector;        // +0x00 (0x18 B)
    CUtlFactorySymbolTable m_SymbolTable; // +0x18 (0x80 B)
};

static_assert(sizeof(CUtlStringMap<void*>) == 0x98, "CUtlStringMap size mismatch");

// src: RTTI server.dll:0xdba6d8 .?AVCModifierFactoryDictionary@@ (single-class hierarchy)
class CModifierFactoryDictionary {
public:
    CModifierFactoryDictionary() : m_Factories(false, 128) {}
    ~CModifierFactoryDictionary() = default;

    virtual void InstallFactory(IModifierFactory* pFactory, const char* pClassName); // slot 0 (server.dll:0x2a4dd0)
    virtual IModifierFactory* FindFactory(const char* pClassName) const;             // slot 1 (server.dll:0x2a4e60)
    virtual void* CreateModifier(const char* pClassName);                            // slot 2 (server.dll:0x2a4ef0)
    virtual int GetFactoryCount() const;                                             // slot 3 (server.dll:0x2a4eb0)

    CUtlStringMap<IModifierFactory*> m_Factories; // +0x08..+0xa0
};

static_assert(sizeof(CModifierFactoryDictionary) == 0xa0, "CModifierFactoryDictionary size mismatch");

// src: RTTI server.dll:0xde5d18 .?AVCTalentFactoryDictionary@@ (single-class hierarchy)
class CTalentFactoryDictionary {
public:
    CTalentFactoryDictionary() : m_Factories(false, 128) {}
    ~CTalentFactoryDictionary() = default;

    virtual void InstallFactory(ITalentFactory* pFactory, const char* pClassName); // slot 0 (server.dll:0x34d3e0)
    virtual ITalentFactory* FindFactory(const char* pClassName) const;             // slot 1 (server.dll:0x2a4e60)
    virtual int GetFactoryCount() const;                                           // slot 2 (server.dll:0x2a4eb0)

    CUtlStringMap<ITalentFactory*> m_Factories; // +0x08..+0xa0
};

static_assert(sizeof(CTalentFactoryDictionary) == 0xa0, "CTalentFactoryDictionary size mismatch");

// forceinline: inlined into all 705 LINK_MODIFIER_TO_CLASS .CRT$XCU inits in server.dll (0x003750..0x050eb0)
__forceinline CModifierFactoryDictionary* GetModifierFactoryDictionary() {
    static CModifierFactoryDictionary s_Dictionary;
    return &s_Dictionary;
}

// forceinline: inlined into all 128 LINK_TALENT_TO_CLASS .CRT$XCU inits in server.dll (0x041590..0x048da0)
__forceinline CTalentFactoryDictionary* GetTalentFactoryDictionary() {
    static CTalentFactoryDictionary s_Dictionary;
    return &s_Dictionary;
}
