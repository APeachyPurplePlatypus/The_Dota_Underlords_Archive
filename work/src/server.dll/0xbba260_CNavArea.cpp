// src: RTTI (`??_7CNavArea@@6B@`, `.?AVCNavPoly@@`);
//      str (`"Attributes"`, `"NavAttributes"`);
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!g_pMemAlloc.
// Area: engine | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CNavArea translation unit (nav_area.cpp).

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/tier0_memalloc.h"
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct CNavMemPtr {
    void* m_pMem;
    ~CNavMemPtr() {
        if (m_pMem) {
            g_pMemAlloc->Free(m_pMem);
            m_pMem = nullptr;
        }
    }
};
static_assert(sizeof(CNavMemPtr) == 8, "CNavMemPtr size");

struct CNavAreaAuxData {
    CNavMemPtr m_aSlots[2]; // +0x00..+0x10
    uint64_t m_nFlags;      // +0x10
    CNavMemPtr m_pExtra;    // +0x18
};
static_assert(sizeof(CNavAreaAuxData) == 0x20, "CNavAreaAuxData size");

struct CNavAttrMask {
    uint64_t m_nBits;
    CNavAttrMask() : m_nBits(0) {}
};
static_assert(sizeof(CNavAttrMask) == 8, "CNavAttrMask size");

struct CNavPoly {
    virtual ~CNavPoly() = default;                                       // slot 0 (+0x00)
    virtual void NavSlot1();                                             // slot 1 (+0x08)
    virtual void NavSlot2();                                             // slot 2 (+0x10)
    virtual void NavSlot3();                                             // slot 3 (+0x18)
    virtual CNavAttrMask GetSerializableAttributeMask();                 // slot 4 (+0x20)

    void BaseOnDestroy();                                                // server.dll:0xbb26f0

    uint32_t m_id;            // +0x08
    uint32_t m_nHullIndex;    // +0x0c
    float m_nwCorner[3];      // +0x10
    float m_seCorner[3];      // +0x1c
    float m_flNeZ;            // +0x28
    float m_flSwZ;            // +0x2c
    float m_center[3];        // +0x30
    float m_flInvDxCorners;   // +0x3c
    float m_flInvDyCorners;   // +0x40
    uint32_t m_nPlace;        // +0x44
    uint64_t m_pParent;       // +0x48
    uint64_t m_pNextOpen;     // +0x50
    uint64_t m_pPrevOpen;     // +0x58
    uint32_t m_openMarker;    // +0x60
    uint32_t m_marker;        // +0x64
    float m_flTotalCost;      // +0x68
    float m_flCostSoFar;      // +0x6c
    uint64_t m_pNavMesh;      // +0x70
    uint64_t m_pOwnerArea;    // +0x78
    uint64_t m_nPolyFlags;    // +0x80
};
static_assert(sizeof(CNavPoly) == 0x88, "CNavPoly size");

struct CNavKeyValues {
    uint64_t GetUint64(const char* pszKey, uint64_t nDefault);           // server.dll:0xbe0e10
    void SetUint64(const char* pszKey, uint64_t nValue);                 // server.dll:0xbe8260
};

struct CNavAreaHelpers {
    static void PostDestroyCleanup(CNavPoly* pArea);                     // server.dll:0xbbbbd0
    static int UpdateBlockedImpl(void* pArea, void* a, void* b, void* c, int d, void* e); // server.dll:0xbc0d70
    static void MarkBlockedDirty(void* pArea);                           // server.dll:0xbb9c10
    static void ParseAttributeBit(uint64_t* pOutMask, const char* pszVal);// server.dll:0xbb8460
};

class CNavArea : public CNavPoly {
public:
    virtual ~CNavArea() override;                                        // server.dll:0xbb87f0 (311 B)

    void OnDestroy();                                                    // server.dll:0xbba260 (27 B)
    int UpdateBlocked(void* a, void* b, void* c, int d, void* e);        // server.dll:0xbbffb0 (59 B)
    void SaveAttributes(void* pUnused, CNavKeyValues* pKV);              // server.dll:0xbbade0 (62 B)
    void ParseAttribute(void* pUnused, const char* pszKey, const char* pszVal); // server.dll:0xbbae30 (72 B)
    void LoadAttributes(void* pUnused, CNavKeyValues* pKV);              // server.dll:0xbbad90 (76 B)

    uint64_t m_attributeFlags;       // +0x88
    CNavAreaAuxData* m_pAuxData;     // +0x90
    uint64_t m_aAreaMetrics[3];      // +0x98..+0xb0
    CNavMemPtr m_aConnectionsA[4];   // +0xb0..+0xd0
    CNavMemPtr m_aConnectionsB[4];   // +0xd0..+0xf0
};
static_assert(offsetof(CNavArea, m_attributeFlags) == 0x88, "CNavArea::m_attributeFlags");
static_assert(offsetof(CNavArea, m_pAuxData) == 0x90, "CNavArea::m_pAuxData");
static_assert(offsetof(CNavArea, m_aConnectionsA) == 0xb0, "CNavArea::m_aConnectionsA");
static_assert(offsetof(CNavArea, m_aConnectionsB) == 0xd0, "CNavArea::m_aConnectionsB");
static_assert(sizeof(CNavArea) == 0xf0, "CNavArea size");

// server.dll:0xbb87f0 (311 B)
CNavArea::~CNavArea() {
    if (m_pAuxData) {
        delete m_pAuxData;
    }
}

// server.dll:0xbba260 (27 B)
void CNavArea::OnDestroy() {
    BaseOnDestroy();
    CNavAreaHelpers::PostDestroyCleanup(this);
}

// server.dll:0xbbffb0 (59 B)
int CNavArea::UpdateBlocked(void* a, void* b, void* c, int d, void* e) {
    int nResult = CNavAreaHelpers::UpdateBlockedImpl(this, a, b, c, d, e);
    CNavAreaHelpers::MarkBlockedDirty(this);
    return nResult;
}

// server.dll:0xbbade0 (62 B)
void CNavArea::SaveAttributes(void* pUnused, CNavKeyValues* pKV) {
    (void)pUnused;
    uint64_t nMask = GetSerializableAttributeMask().m_nBits;
    pKV->SetUint64("Attributes", m_attributeFlags & nMask);
}

// server.dll:0xbbae30 (72 B)
void CNavArea::ParseAttribute(void* pUnused, const char* pszKey, const char* pszVal) {
    (void)pUnused;
    if (V_stricmp_fast(pszKey, "NavAttributes") == 0) {
        uint64_t nAttr;
        CNavAreaHelpers::ParseAttributeBit(&nAttr, pszVal);
        m_attributeFlags |= nAttr;
    }
}

// server.dll:0xbbad90 (76 B)
void CNavArea::LoadAttributes(void* pUnused, CNavKeyValues* pKV) {
    (void)pUnused;
    uint64_t nLoaded = pKV->GetUint64("Attributes", 0);
    uint64_t nMask = GetSerializableAttributeMask().m_nBits;
    m_attributeFlags = nLoaded & nMask;
}
