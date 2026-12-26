// Cross-DLL reloc-aware twins batch 16 - CEconItem factory (gem-w2 r9)
// Canonical recipe: game (14.29.30148, valve profile, flags: /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// Zero shared header edits.
//
// Group:
//   1. client.dll:0x9250f0 / server.dll:0x9cdd20 (92 B x 2 = 184 B) CreateEconItem (CEconItem::CEconItem)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

namespace GCSDK {
// src: RTTI (.?AVCSharedObject@GCSDK@@)
class CSharedObject {
public:
    virtual ~CSharedObject() = 0;
};
} // namespace GCSDK

// src: RTTI (.?AVIEconItemInterface@@)
class IEconItemInterface {
public:
    virtual ~IEconItemInterface() = 0;
};

// src: RTTI (.?AVCEconItem@@) matching client.dll:0x9250f0 / server.dll:0x9cdd20
class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    CEconItem()
        : m_ulID(0),
          m_ulOriginalID(0),
          m_unDefIndex(0),
          m_unQuality(0),
          m_unInventoryAndOrigin(0x1ffff),
          m_pInteriorItem(nullptr) {}

    ~CEconItem() override;

    uint64_t m_ulID;               // +0x10
    uint64_t m_ulOriginalID;       // +0x18
    uint64_t m_ulAccountID;        // +0x20
    uint32_t m_unDefIndex;         // +0x28
    uint32_t m_unLevel;            // +0x2c
    uint32_t m_unQuality;          // +0x30
    uint32_t m_unInventoryAndOrigin; // +0x34
    uint64_t m_nReserved38;        // +0x38
    uint64_t m_nReserved40;        // +0x40
    void* m_pInteriorItem;         // +0x48
};
static_assert(sizeof(CEconItem) == 0x50, "CEconItem size mismatch");
static_assert(offsetof(CEconItem, m_unInventoryAndOrigin) == 0x34, "m_unInventoryAndOrigin offset mismatch");
static_assert(offsetof(CEconItem, m_pInteriorItem) == 0x48, "m_pInteriorItem offset mismatch");

void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

void operator delete(void*) noexcept {}

// src: guess - CEconItem factory matching client.dll:0x9250f0 / server.dll:0x9cdd20
CEconItem* CreateEconItem() {
    return new CEconItem();
}
