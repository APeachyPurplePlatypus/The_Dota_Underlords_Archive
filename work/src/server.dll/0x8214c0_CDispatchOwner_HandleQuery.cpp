// src: disasm (server.dll:0x8214c0, 70 B)
#include <cstdint>

class IMemAlloc_8214c0 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28 (slot 5)
};

extern "C" __declspec(dllimport) IMemAlloc_8214c0* g_pMemAlloc;

struct CTempResultBuf_8214c0 {
    void* m_pInput;
    void* m_pOwner;
    void* m_pMemory;
    uint16_t m_nCount;
    uint16_t m_nFlags;
    uint32_t m_nReserved;
    uint64_t m_aInlineSlot[2];

    CTempResultBuf_8214c0(void* pInput, void* pOwner) {
        m_pInput = pInput;
        m_nCount = 0;
        m_nFlags = 0;
        m_pMemory = nullptr;
        m_pOwner = pOwner;
    }

    ~CTempResultBuf_8214c0() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pMemory);
        }
    }
};

class CDispatchOwner_8214c0 {
public:
    void ExecuteQuery(CTempResultBuf_8214c0* pBuf);
    bool HandleQuery(void* pInput);
};

bool CDispatchOwner_8214c0::HandleQuery(void* pInput) {
    CTempResultBuf_8214c0 buf(pInput, this);
    ExecuteQuery(&buf);
    return false;
}
