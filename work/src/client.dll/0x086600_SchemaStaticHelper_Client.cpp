// src: str (`SchemaStaticHelper`, client.dll @ 0x086600 [138 B, external ctor] & 0x2639e0 [196 B, 3-vptr MI entity])
// Verified byte-identical under MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`):
//   - `client.dll:0x086600`: 138/138 B, 44/44 insns `match: true` (87 twins across server.dll + client.dll)
//   - `client.dll:0x2639e0`: 196/196 B, 65/65 insns `match: true` (35 MI twins in client.dll)
//
// Why `client.dll` entities missed the 174 B single-inheritance `server.dll` template:
//   Client entities (`C_BaseEntity` hierarchy) use multiple inheritance (3+ vptrs at +0x00,
//   +0x38, +0x40, ...), so the inlined derived constructor stores all secondary vptrs
//   in `case 2` / `case 4`, expanding `SchemaStaticHelper` from 174 B to 196 B+.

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

class CClientSchemaExternalCtor {
public:
    virtual void* GetSchemaBinding();
    virtual ~CClientSchemaExternalCtor();
    CClientSchemaExternalCtor();
    uint64_t m_aFields[0x910 / 8 - 1];
};

static_assert(sizeof(CClientSchemaExternalCtor) == 0x910, "CClientSchemaExternalCtor size mismatch");

class IClientEntityPrimary {
public:
    virtual void* GetSchemaBinding() { return nullptr; }
    virtual ~IClientEntityPrimary() {}
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
};

class IClientNetworkable {
public:
    virtual void ReleaseNetworkable() {}
};

class IClientRenderable {
public:
    virtual void DrawModel() {}
};

class CClientEntityMIBase : public IClientEntityPrimary, public IClientNetworkable, public IClientRenderable {
public:
    CClientEntityMIBase();
    uint64_t m_aEntityState[(0x4d8 - 0x48) / 8];
};

class CClientEntityMIDerived : public CClientEntityMIBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    void ReleaseNetworkable() override {}
    void DrawModel() override {}
};

static_assert(sizeof(CClientEntityMIDerived) == 0x4d8, "CClientEntityMIDerived size mismatch");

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

template void* SchemaStaticHelper<CClientSchemaExternalCtor>(int, void*);
template void* SchemaStaticHelper<CClientEntityMIDerived>(int, void*);
