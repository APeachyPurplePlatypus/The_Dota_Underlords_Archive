// src: server.dll Wave 41 Pure Destructors & Helpers (canonical 14.29.30148):
//      0x7e6f40 CBaseFlex::~CBaseFlex (676 B)
//      0x7b2510 CPoolVecOwner7B2510::DestroyAndFree (215 B)
//      0x4215c0 CSosEventInfoWithFieldData_t::`scalar deleting destructor' (162 B)
//      0x2cdb70 CDAC_Pathfinder::~CDAC_Pathfinder (232 B)
//      0x420930 CSoundQuery420930::QuerySingle (300 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* p, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// 1. server.dll:0x7e6f40 (676 B) — CBaseFlex::~CBaseFlex
// ============================================================================
struct CSceneEventEntry60 {
    uint64_t m_aEventFields[12];
};
static_assert(sizeof(CSceneEventEntry60) == 0x60, "CSceneEventEntry60");

struct CFlexRBTree {
    struct Iterator_t {
        Iterator_t() {}
        Iterator_t(uint16_t i) : index(i) {}
        uint16_t index;
    };

    void RemoveAll(); // src: server.dll:0x813940

    void Purge() {
        RemoveAll();
        m_FirstFree = 0xFFFF;
        m_Memory.Purge();
        m_LastAlloc = Iterator_t(0xFFFF);
    }

    ~CFlexRBTree() {
        Purge();
    }

    uint64_t m_pLessFunc;                // +0x00
    CUtlMemory<uint64_t, int> m_Memory;  // +0x08..+0x17
    uint16_t m_Root;                     // +0x18
    uint16_t m_NumElements;              // +0x1a
    uint16_t m_FirstFree;                // +0x1c
    Iterator_t m_LastAlloc;              // +0x1e
    uint64_t m_pElements;                // +0x20
};
static_assert(sizeof(CFlexRBTree) == 0x28, "CFlexRBTree");

class IHandleEntity {
public:
    virtual ~IHandleEntity() {}
};
class CEntityInstance : public IHandleEntity {};
class CGameEntity : public CEntityInstance {};
class CBaseEntity : public CGameEntity {};
class CBaseModelEntity : public CBaseEntity {};
class CBaseAnimating : public CBaseModelEntity {
public:
    ~CBaseAnimating(); // src: server.dll:0x430b80
    uint8_t m_aAnimatingFields[0x798];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating");

class CBaseAnimatingOverlay : public CBaseAnimating {
public:
    ~CBaseAnimatingOverlay() {}
};

class CBaseFlex : public CBaseAnimatingOverlay {
public:
    virtual ~CBaseFlex();

    CUtlVector<uint64_t> m_Vec7A0;                 // +0x7a0..+0x7b7
    uint64_t m_aFlexFields7B8[2];                  // +0x7b8..+0x7c7
    CUtlVector<CSceneEventEntry60*> m_SceneEvents; // +0x7c8..+0x7df
    CFlexRBTree m_FlexTree;                        // +0x7e0..+0x807
    CUtlVector<uint64_t> m_Vec808;                 // +0x808..+0x81f
};
static_assert(offsetof(CBaseFlex, m_Vec7A0) == 0x7a0, "m_Vec7A0");
static_assert(offsetof(CBaseFlex, m_SceneEvents) == 0x7c8, "m_SceneEvents");
static_assert(offsetof(CBaseFlex, m_FlexTree) == 0x7e0, "m_FlexTree");
static_assert(offsetof(CBaseFlex, m_Vec808) == 0x808, "m_Vec808");

CBaseFlex::~CBaseFlex() {
    m_FlexTree.RemoveAll();
    m_SceneEvents.PurgeAndDeleteElements();
}

// ============================================================================
// 2. server.dll:0x7b2510 (215 B) — CPoolVecOwner7B2510::DestroyAndFree
// ============================================================================
struct CPoolChunkNode {
    CPoolChunkNode* m_pNext;
};

struct CPoolMember08 {
    void ClearItems(); // src: server.dll:0x7e2580

    ~CPoolMember08() {
        ClearItems();
        if (m_pHead) {
            CPoolChunkNode* pCur = m_pHead;
            while (pCur) {
                CPoolChunkNode* pFree = pCur;
                pCur = pCur->m_pNext;
                g_pMemAlloc->Free(pFree);
            }
            m_pHead = nullptr;
            m_nChunkCount = 0;
        }
    }

    CPoolChunkNode* m_pHead; // +0x00
    int32_t m_nChunkCount;   // +0x08
    uint32_t m_nPoolFlags;   // +0x0c
    uint64_t m_aPoolRest[8]; // +0x10..+0x4f
};
static_assert(sizeof(CPoolMember08) == 0x50, "CPoolMember08");

struct CPoolVecOwner7B2510 {
    uint64_t m_nOwnerHeader;       // +0x00
    CPoolMember08 m_Pool;          // +0x08..+0x57
    CUtlVector<uint64_t> m_Vec58;  // +0x58..+0x6f

    CPoolVecOwner7B2510* DestroyAndFree() {
        this->~CPoolVecOwner7B2510();
        operator delete(this, sizeof(CPoolVecOwner7B2510));
        return this;
    }
};
static_assert(sizeof(CPoolVecOwner7B2510) == 0x70, "CPoolVecOwner7B2510");

CPoolVecOwner7B2510* DestroyPoolVecOwner7B2510(CPoolVecOwner7B2510* pObj) {
    return pObj->DestroyAndFree();
}

// ============================================================================
// 3. server.dll:0x4215c0 (162 B) — CSosEventInfoWithFieldData_t::??_G
// ============================================================================
struct CSosSmallBuf10 {
    CSosSmallBuf10() : m_nCount(0), m_nCapacity(3), m_nBufAlign(0), m_pHeap(nullptr) {}

    void* Base() {
        if (m_nCapacity == 0) {
            return nullptr;
        }
        return (static_cast<uint16_t>(m_nCapacity) <= 3u)
            ? static_cast<void*>(m_aInline)
            : m_pHeap;
    }

    ~CSosSmallBuf10() {
        m_nCount = 0;
        if (static_cast<uint16_t>(m_nCapacity) > 3u) {
            g_pMemAlloc->Free(Base());
        }
        m_nCapacity = 3;
    }

    int16_t m_nCount;      // +0x00
    int16_t m_nCapacity;   // +0x02
    uint32_t m_nBufAlign;  // +0x04
    union {
        void* m_pHeap;
        uint64_t m_aInline[8]; // +0x08..+0x47
    };
};
static_assert(sizeof(CSosSmallBuf10) == 0x48, "CSosSmallBuf10");

class CSosEventInfo_t {
public:
    virtual ~CSosEventInfo_t() {}
};

class CSosEventInfoWithFieldData_t : public CSosEventInfo_t {
public:
    CSosEventInfoWithFieldData_t() = default;
    ~CSosEventInfoWithFieldData_t() override = default;

    uint64_t m_nBaseField08;               // +0x08
    CSosSmallBuf10 m_Buf10;                // +0x10..+0x57
    CUtlMemory<uint64_t, int> m_FieldData; // +0x58..+0x67
    uint64_t m_aSosExtra[6];               // +0x68..+0x97
};
static_assert(sizeof(CSosEventInfoWithFieldData_t) == 0x98, "CSosEventInfoWithFieldData_t");

CSosEventInfoWithFieldData_t* MakeSosEvent() {
    return new CSosEventInfoWithFieldData_t();
}

void ForceSosEventDtor(CSosEventInfoWithFieldData_t* p) {
    CSosEventInfo_t* pBase = p;
    delete pBase;
}

// ============================================================================
// 4. server.dll:0x2cdb70 (232 B) — CDAC_Pathfinder::~CDAC_Pathfinder
// ============================================================================
struct CDACPathCell38 {
    uint64_t m_aCellFields[4];       // +0x00..+0x1f
    CUtlVector<uint64_t> m_vecLinks; // +0x20..+0x37
};
static_assert(sizeof(CDACPathCell38) == 0x38, "CDACPathCell38");

struct CDACPathTail318 {
    ~CDACPathTail318(); // src: server.dll:0x2cf540
    uint64_t m_nTailField;
};

class IGameSystem {
public:
    virtual void GameSystemSlot00() {}
    ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    uint64_t m_aAutoFields[2]; // +0x08..+0x17
};
static_assert(sizeof(CAutoGameSystem) == 0x18, "CAutoGameSystem");

class CDAC_Pathfinder : public CAutoGameSystem {
public:
    virtual ~CDAC_Pathfinder();

    CDACPathCell38* m_aGrid[8][8]; // +0x18..+0x217
    uint64_t m_aPathMid[32];       // +0x218..+0x317
    CDACPathTail318 m_Tail318;     // +0x318
};
static_assert(offsetof(CDAC_Pathfinder, m_aGrid) == 0x18, "m_aGrid");
static_assert(offsetof(CDAC_Pathfinder, m_Tail318) == 0x318, "m_Tail318");

CDAC_Pathfinder::~CDAC_Pathfinder() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            delete m_aGrid[i][j];
        }
    }
}

// ============================================================================
// 5. server.dll:0x420930 (300 B) — CSoundQuery420930::QuerySingle
// ============================================================================
class CSoundQuery420930 {
public:
    virtual void Slot00() = 0;
    virtual void QueryBatch(void* pArg1, void* pArg2, CUtlVector<void*>* pIn, CUtlVector<void*>* pOut) = 0; // +0x08

    void* QuerySingle(void* pArg1, void* pArg2, void* pKey) {
        void* pOutVal = nullptr;
        CUtlVector<void*> vecIn(&pKey, 1, 1);
        CUtlVector<void*> vecOut(&pOutVal, 1, 0);
        QueryBatch(pArg1, pArg2, &vecIn, &vecOut);
        return (vecOut.Count() == 1) ? pOutVal : nullptr;
    }
};

void* InvokeSoundQuery420930(CSoundQuery420930* pSys, void* a1, void* a2, void* a3) {
    return pSys->QuerySingle(a1, a2, a3);
}
