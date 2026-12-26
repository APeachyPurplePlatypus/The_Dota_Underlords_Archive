// src: RTTI vtable scalar deleting destructor with inlined CStrongHandle release via the resource-system global (generated sweep, w38_sdd2)
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
void operator delete(void*, size_t);
struct CResourceEntry { uint32_t unk00; uint32_t unk04; uint32_t unk08; uint32_t unk0c; unsigned char m_nFlags; uint8_t unk11; uint16_t unk12; uint32_t unk14; volatile long m_nRefs; };  // volatile: interlocked refcount word, as _InterlockedDecrement takes a volatile long*
class IResourceHandleUtils { public: virtual void v0(); virtual void v1(); virtual void DestroyResource(CResourceEntry*); virtual void v3(); virtual void PreRelease(CResourceEntry*, int, void*); };
extern IResourceHandleUtils* g_pResourceHandleUtils;
struct CStrongHandle { CResourceEntry* m_pData;
  ~CStrongHandle() { if (m_pData && g_pResourceHandleUtils) {
      if (m_pData->m_nFlags & 0x20) g_pResourceHandleUtils->PreRelease(m_pData, 2, &m_pData);
      _InterlockedDecrement(&m_pData->m_nRefs);
      if (g_pResourceHandleUtils && m_pData->m_nRefs == 0) g_pResourceHandleUtils->DestroyResource(m_pData);
      m_pData = 0; } } };
struct IProceduralLayerRenderer { virtual ~IProceduralLayerRenderer() {} };

template <int kTag> class __declspec(novtable) CCls_748e30 : public IProceduralLayerRenderer { // client.dll 0x748e30
public:
    uint32_t unk08; uint32_t unk0c; uint32_t unk10; uint32_t unk14; uint32_t unk18; uint32_t unk1c; uint32_t unk20; uint32_t unk24;
    CStrongHandle m_hRes;
    uint32_t unk30; uint32_t unk34; uint32_t unk38; uint32_t unk3c; uint32_t unk40; uint32_t unk44; uint32_t unk48; uint32_t unk4c; uint32_t unk50; uint32_t unk54; uint32_t unk58; uint32_t unk5c; uint32_t unk60; uint32_t unk64;
    virtual ~CCls_748e30() {}
};
template class CCls_748e30<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CResourceEntry) == 28, "CResourceEntry size");
static_assert(offsetof(CResourceEntry, m_nFlags) == 16, "CResourceEntry::m_nFlags");
static_assert(offsetof(CResourceEntry, m_nRefs) == 24, "CResourceEntry::m_nRefs");
static_assert(sizeof(CCls_748e30<0>) == 104, "CCls_748e30 size");
static_assert(offsetof(CCls_748e30<0>, m_hRes) == 40, "CCls_748e30::m_hRes");
