// src: RTTI ?$CToolObjectFactory@VCEnvDeferredLightPreviewer@@ (client.dll:0x5c9a80)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
inline void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void*) noexcept {}

class IToolObject {
public:
    virtual ~IToolObject() = default;
};

class CToolObjectBase : public IToolObject {
public:
    explicit CToolObjectBase(void* pEntity) : m_pEntity(pEntity) {}
    void* m_pEntity; // +0x08
};

struct ColorF {
    float r, g, b, a;
    ColorF() : r(255.0f), g(255.0f), b(255.0f), a(255.0f) {}
};

struct PreviewHandle {
    uint32_t m_nVal;
    PreviewHandle() : m_nVal(0) {}
};

class CEnvDeferredLightPreviewer : public CToolObjectBase {
public:
    explicit CEnvDeferredLightPreviewer(void* pEntity)
        : CToolObjectBase(pEntity)
        , m_nState(0)
        , m_nFlags(0)
    {}

    uint64_t m_nState;          // +0x10
    ColorF m_color;             // +0x18
    uint32_t m_nFlags;          // +0x28
    PreviewHandle m_handles[8]; // +0x2c..+0x4b
    uint32_t m_nTail;           // +0x4c
};
static_assert(sizeof(CEnvDeferredLightPreviewer) == 0x50, "CEnvDeferredLightPreviewer size");

class IToolObjectFactory {
public:
    virtual IToolObject* Create(void* pEntity) = 0;
};

template <class T>
class CToolObjectFactory : public IToolObjectFactory {
public:
    virtual IToolObject* Create(void* pEntity) { return new T(pEntity); }
};

template class CToolObjectFactory<CEnvDeferredLightPreviewer>;