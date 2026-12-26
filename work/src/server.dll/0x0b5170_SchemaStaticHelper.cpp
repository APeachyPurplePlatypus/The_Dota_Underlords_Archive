// src: str SchemaStaticHelper (server.dll @ 0x0b5170, 174 B)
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

class CEntityBase {
public:
    virtual void* GetSchemaBinding() { return nullptr; }
    virtual ~CEntityBase() {}
    CEntityBase();
    uint64_t unk8[0x530 / 8];
};

class CDACEntityDerived : public CEntityBase {
public:
    virtual void* GetSchemaBinding() override { return nullptr; }
    virtual ~CDACEntityDerived() override {}
};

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

template void* SchemaStaticHelper<CDACEntityDerived>(int, void*);
