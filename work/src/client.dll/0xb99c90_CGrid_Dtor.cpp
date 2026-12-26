// src: RTTI (.?AVCGrid@panorama@@ in client.dll)
// Reconstructed panorama::CGrid::~CGrid (client.dll:0xb99c90, 394 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

extern "C" {
struct IMemAlloc_t {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};
__declspec(dllimport) extern IMemAlloc_t* g_pMemAlloc;
}

namespace panorama {

struct GridEventType_t {
    uint16_t m_unType;
};

struct GridEventDelegate_t {
    void* m_pObj;
    void* m_pFunc;
};

#define GR_PAD4(n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3();
#define GR_PAD16(n) GR_PAD4(n##a) GR_PAD4(n##b) GR_PAD4(n##c) GR_PAD4(n##d)
#define GR_PAD64(n) GR_PAD16(n##a) GR_PAD16(n##b) GR_PAD16(n##c) GR_PAD16(n##d)

class IUIPanelGrid {
public:
    GR_PAD64(a) GR_PAD64(b) // 128 slots (0x400)
    virtual void p128(); virtual void p129(); virtual void p130(); virtual void p131();
    virtual void p132(); virtual void p133(); virtual void p134(); virtual void p135();
    virtual void p136(); virtual void p137(); virtual void p138(); virtual void p139();
    virtual void RemoveClass(uint64_t sym); // slot 140 (+0x460)
};

#undef GR_PAD64
#undef GR_PAD16
#undef GR_PAD4

class IUIEngineGrid {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual void UnregisterEventHandler(const GridEventType_t& type, const GridEventDelegate_t& del); // slot 46 (+0x170)
};

extern IUIEngineGrid* g_pUIEngine;   // src: client.dll:0x1121670
extern GridEventType_t g_Event_GridA; // src: client.dll:0x104c1f8
extern GridEventType_t g_Event_GridB; // src: client.dll:0x104c1fc
extern uint64_t g_Sym_GridClass;     // src: client.dll:0x104d230

struct GridUtlMemory {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~GridUtlMemory() { Purge(); }
};

struct GridUtlVector {
    int32_t m_Size;
    GridUtlMemory m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~GridUtlVector() { Purge(); }
};

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0
    IUIPanelGrid* m_pPanel; // +0x08
    void* m_pField10;       // +0x10
    void* m_pField18;       // +0x18
};

class CGrid : public CPanel2D {
public:
    ~CGrid() override;
    bool OnGridEventA(void* pEvent); // src: guess - client.dll:0xb9bce0
    bool OnGridEventB(void* pEvent); // src: guess - client.dll:0xb9bc90

    bool m_bRegistered;            // +0x20
    void* m_pField28;              // +0x28
    void* m_pField30;              // +0x30
    GridUtlVector m_vecRows;       // +0x38
    void* m_pField50;              // +0x50
    void* m_pField58;              // +0x58
    void* m_pField60;              // +0x60
    void* m_pField68;              // +0x68
    void* m_pField70;              // +0x70
    void* m_pField78;              // +0x78
    void* m_pField80;              // +0x80
    void* m_pField88;              // +0x88
    void* m_pField90;              // +0x90
    void* m_pField98;              // +0x98
    void* m_pFieldA0;              // +0xa0
    void* m_pFieldA8;              // +0xa8
    void* m_pFieldB0;              // +0xb0
    GridUtlVector m_vecCols;       // +0xb8

    uint8_t m_aUnnamedTail[0xe0 - 0xd0]; // +0xd0; src: size passed to operator delete at client.dll:0xb99e20
};
static_assert(sizeof(CGrid) == 0xe0, "CGrid size");

// client.dll:0xb99c90 (394 B)
CGrid::~CGrid() {
    if (m_bRegistered) {
        GridEventDelegate_t delA;
        GridEventDelegate_t delB;
        GridEventType_t typeA;
        GridEventType_t typeB;
        if (g_pUIEngine) {
            delA.m_pObj = this;
            bool (CGrid::*pfnA)(void*) = &CGrid::OnGridEventA;
            delA.m_pFunc = *reinterpret_cast<void**>(&pfnA);
            typeA = g_Event_GridA;
            g_pUIEngine->UnregisterEventHandler(typeA, delA);
        }
        if (g_pUIEngine) {
            delB.m_pObj = this;
            bool (CGrid::*pfnB)(void*) = &CGrid::OnGridEventB;
            delB.m_pFunc = *reinterpret_cast<void**>(&pfnB);
            typeB = g_Event_GridB;
            g_pUIEngine->UnregisterEventHandler(typeB, delB);
        }
        m_pPanel->RemoveClass(g_Sym_GridClass);
    }
}

} // namespace panorama
