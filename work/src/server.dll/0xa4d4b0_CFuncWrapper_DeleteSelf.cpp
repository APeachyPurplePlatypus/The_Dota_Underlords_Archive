// src: disasm (server.dll:0xa4d4b0, 88 B)
#include <cstdint>

class ISubFuncBase_a4d4b0 {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void DeleteThis(bool bDealloc) = 0; // +0x20 (slot 4)
};

struct CFuncStorage_a4d4b0 {
    uint64_t m_aInlineFunc[7];
    ISubFuncBase_a4d4b0* m_pImpl;

    void Tidy() {
        if (m_pImpl) {
            void* pSelf = this;
            m_pImpl->DeleteThis(static_cast<void*>(m_pImpl) != pSelf);
            m_pImpl = nullptr;
        }
    }
};
static_assert(__builtin_offsetof(CFuncStorage_a4d4b0, m_pImpl) == 0x38, "impl");

class CFuncWrapper_a4d4b0 {
public:
    uint64_t m_vptr;
    uint64_t m_pOwner;
    CFuncStorage_a4d4b0 m_SubFunc;

    void DeleteSelf(bool bDealloc);
};
static_assert(sizeof(CFuncWrapper_a4d4b0) == 0x50, "size");

void CFuncWrapper_a4d4b0::DeleteSelf(bool bDealloc) {
    m_SubFunc.Tidy();
    if (bDealloc) {
        ::operator delete(this, sizeof(CFuncWrapper_a4d4b0));
    }
}
