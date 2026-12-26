// src: guess - shrink four IMemAlloc-backed buffers to exact counts (server.dll:0xbd2820, 264 B)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* AllocSimple(size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* ReallocSimple(void* pMem, size_t nSize) = 0;
    virtual void Free(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void FreeSimple(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

struct Elem20 {
    uint32_t m_a[5];
};

struct Elem16 {
    uint64_t m_a;
    uint64_t m_b;
};

template <class T>
struct HeapBuffer {
    int m_nCount;
    T* m_pData;

    void Compact() {
        if (m_nCount > 0) {
            m_pData = static_cast<T*>(
                g_pMemAlloc->ReallocSimple(m_pData, static_cast<size_t>(m_nCount) * sizeof(T)));
        } else {
            g_pMemAlloc->FreeSimple(m_pData);
            m_pData = nullptr;
        }
    }
};

struct BufferSet {
    HeapBuffer<Elem20> m_a;
    HeapBuffer<Elem16> m_b;
    HeapBuffer<Elem20> m_c;
    HeapBuffer<Elem16> m_d;
};

class CBufferOwner {
public:
    void* m_pOwner;
    BufferSet* m_pSets;

    void CompactAll();
};

void CBufferOwner::CompactAll() {
    m_pSets->m_a.Compact();
    m_pSets->m_b.Compact();
    m_pSets->m_c.Compact();
    m_pSets->m_d.Compact();
}
