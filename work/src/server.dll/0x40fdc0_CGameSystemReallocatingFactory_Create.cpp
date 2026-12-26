// src: RTTI CGameSystemReallocatingFactory<T,T>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
inline void* operator new(size_t, void* p) noexcept { return p; }
class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
inline void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void*) noexcept {}

#define SLOT(n) virtual void Slot##n();
class CBaseGameSystem {
public:
    CBaseGameSystem();
    virtual ~CBaseGameSystem();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20)
    SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30)
    SLOT(31) SLOT(32) SLOT(33) SLOT(34)
    virtual void SetGameSystem(CBaseGameSystem* pSystem);
    uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
};

class CRenderGameSystem : public CBaseGameSystem {
public:
    CRenderGameSystem();
    uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
};

class IGameSystemFactory { public: virtual CBaseGameSystem* Create() = 0; };

template <class T>
class CGameSystemReallocatingFactory : public IGameSystemFactory {
public:
    virtual CBaseGameSystem* Create() {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        if (pMem)
            memset(pMem, 0, sizeof(T));
        T* pSystem = static_cast<T*>(pMem);
        new (pMem) T;
        pSystem->SetGameSystem(pSystem);
        return pSystem;
    }
};
template class CGameSystemReallocatingFactory<CRenderGameSystem>;
