// src: server.dll SchemaClassOps Wave 13 (6 canonical 14.29.30148 funcs = 2,752 B):
//      0x43c260 SchemaVirtualClassOpsWithFieldTypes<CBreakable> (608 B)
//      0x9050e0 SchemaVirtualClassOpsWithFieldTypes<CPointSpotlight> (524 B)
//      0x8fe470 SchemaVirtualClassOpsWithFieldTypes<CPointEntityFinder> (416 B)
//      0x9db7a0 SchemaVirtualValueClassDeleteOpsWithFieldTypes<CEconItemView> (412 B)
//      0x3e06f0 SchemaVirtualValueClassOpsWithFieldTypes<CSequenceTransitioner2> (400 B)
//      0x6e9ca0 SchemaVirtualClassOpsWithFieldTypes<CGameGibManager> (392 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"

struct CUtlSymbolLargeInit13 {
    const char* m_pString;
    CUtlSymbolLargeInit13() : m_pString(nullptr) {}
};

struct CHandleInit13 {
    int32_t m_Index;
    CHandleInit13() : m_Index(-1) {}
};

// ============================================================================
// Exact RTTI primary entity bases
// ============================================================================
class CBaseEntity {
public:
    CBaseEntity(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity() {}                                 // slot 1 (+0x08)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    CBaseModelEntity(); // src: server.dll:0x703570
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class IBreakableWithPropData {
public:
    virtual void BreakableSlot0() {}
};

class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
};

// ============================================================================
// 1. server.dll:0x43c260 (608 B) — CBreakable
// ============================================================================
class CBreakable
    : public CBaseModelEntity
    , public IBreakableWithPropData
    , public CDefaultPlayerPickupVPhysics
{
public:
    int32_t m_nBreakableFlags;                 // +0x648
    CHandleInit13 m_hBreaker;                  // +0x64c
    uint64_t m_aBreakableMid[3];               // +0x650..+0x667
    CUtlSymbolLargeInit13 m_iszSpawnObject;    // +0x668
    uint64_t m_aBreakableMid2[2];              // +0x670..+0x67f
    CUtlSymbolLargeInit13 m_iszPropData;       // +0x680
    uint64_t m_ullBreakablePreIO;              // +0x688
    CEntityIOOutput m_OnBreak;                 // +0x690..+0x6b7
    CEntityOutputTemplate<float> m_OnHealthChanged; // +0x6b8..+0x6df
    uint64_t m_aBreakablePostIO[2];            // +0x6e0..+0x6ef
    CUtlSymbolLargeInit13 m_iszBreakSound;     // +0x6f0
    CUtlSymbolLargeInit13 m_iszGibModel;       // +0x6f8
    uint64_t m_ullBreakableLast;               // +0x700
    CHandleInit13 m_nPerformanceMode;          // +0x708

    CBreakable() {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        struct MaterialsFieldTag {};
        struct ExplosionsFieldTag {};
        SchemaAtomicTypeStorage<MaterialsFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("Materials");
        SchemaAtomicTypeStorage<ExplosionsFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("Explosions");
    }
};
static_assert(sizeof(CBreakable) == 0x710, "CBreakable size");

// ============================================================================
// 2. server.dll:0x9050e0 (524 B) — CPointSpotlight
// ============================================================================
class CPointSpotlight : public CBaseModelEntity {
public:
    uint64_t m_aSpotPre[5];           // +0x638..+0x65f
    CUtlSymbolLargeInit13 m_iszTarget; // +0x660
    CHandleInit13 m_hSpotlight;       // +0x668
    CHandleInit13 m_hSpotlightTarget; // +0x66c
    uint32_t m_aSpotMid[3];           // +0x670..+0x67b
    float m_flSpotlightLength;        // +0x67c
    float m_flHaloScale;              // +0x680
    int32_t m_nSpotFlags;             // +0x684
    CEntityIOOutput m_OnOn;           // +0x688..+0x6af
    CEntityIOOutput m_OnOff;          // +0x6b0..+0x6d7

    CPointSpotlight()
        : m_flHaloScale(1.0f)
    {
        m_flSpotlightLength = 60.0f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pEndType = pScope->FindType_DeclaredClass("CSpotlightEnd");
        SchemaClassFieldStorage<CPointSpotlight>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", 4, 4, pEndType);
    }
};
static_assert(sizeof(CPointSpotlight) == 0x6d8, "CPointSpotlight size");

// ============================================================================
// 3. server.dll:0x8fe470 (416 B) — CPointEntityFinder
// ============================================================================
class CPointEntityFinder : public CBaseEntity {
public:
    CHandleInit13 m_hEntity;             // +0x440
    CUtlSymbolLargeInit13 m_iFilterName; // +0x448
    CHandleInit13 m_hFilter;             // +0x450
    CUtlSymbolLargeInit13 m_iRefName;    // +0x458
    CHandleInit13 m_hReference;          // +0x460
    CEntityIOOutput m_OnFoundEntity;     // +0x468..+0x48f

    CPointEntityFinder() {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CPointEntityFinder>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("EntFinderMethod_t");
    }
};
static_assert(sizeof(CPointEntityFinder) == 0x490, "CPointEntityFinder size");

// ============================================================================
// 5. server.dll:0x9db7a0 (412 B) — CEconItemView
// ============================================================================
class CEconItemViewSubAttr {
public:
    void Clear();                                               // src: server.dll:0x999620
    void CopyFrom(const CEconItemViewSubAttr& src, bool bFlag); // src: server.dll:0x999b60
    uint64_t m_aSubData[5]; // 0x28 B (+0xb0..+0xd7)
};
static_assert(sizeof(CEconItemViewSubAttr) == 0x28, "CEconItemViewSubAttr size");

class CEconItemViewBase {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CEconItemViewBase() {}                           // slot 1 (+0x08)

    void CopyBase(const CEconItemViewBase& src); // src: server.dll:0x9c6f90
    uint64_t m_aBaseData[(0xb0 - 8) / 8];
};
static_assert(sizeof(CEconItemViewBase) == 0xb0, "CEconItemViewBase size");

class CEconItemView : public CEconItemViewBase {
public:
    CEconItemView(); // src: server.dll:0x9c6920
    CEconItemViewSubAttr m_SubAttr; // +0xb0..+0xd7

    CEconItemView& operator=(const CEconItemView& src)
    {
        if (&src != this) {
            CopyBase(src);
            m_SubAttr.Clear();
            m_SubAttr.CopyFrom(src.m_SubAttr, false);
        }
        return *this;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        struct EconItemOriginFieldTag {};
        struct AttributeListFieldTag {};
        SchemaAtomicTypeStorage<EconItemOriginFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("eEconItemOrigin");
        SchemaAtomicTypeStorage<AttributeListFieldTag>::s_pType =
            pScope->FindType_DeclaredClass("CAttributeList");
    }
};
static_assert(sizeof(CEconItemView) == 0xd8, "CEconItemView size");

// ============================================================================
// 6. server.dll:0x3e06f0 (400 B) — CSequenceTransitioner2
// ============================================================================
class CAnimLayerW13 {
public:
    CAnimLayerW13(); // src: server.dll:0x783800
    uint64_t m_aLayerFields[0x48 / 8];
};
static_assert(sizeof(CAnimLayerW13) == 0x48, "CAnimLayerW13 size");

struct TransitioningLayer_t {
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    CAnimLayerW13 m_layer;  // +0x08..+0x4f
    float m_flStartTime;    // +0x50
    float m_flDuration;     // +0x54
    float m_flBlendWeight;  // +0x58
    int32_t m_nLayerOrder;  // +0x5c
};
static_assert(sizeof(TransitioningLayer_t) == 0x60, "TransitioningLayer_t size");

class CSequenceTransitioner2 {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    CSequenceTransitioner2& operator=(const CSequenceTransitioner2& src); // src: server.dll:0x3e5220

    CAnimLayerW13 m_currentLayer;                  // +0x08..+0x4f
    TransitioningLayer_t m_transitioningLayers[4]; // +0x50..+0x1cf
    void* m_pOwner;                                // +0x1d0

    CSequenceTransitioner2()
        : m_pOwner(nullptr)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pLayerType = pScope->FindType_DeclaredClass("TransitioningLayer_t");
        SchemaClassFieldStorage<CSequenceTransitioner2>::s_Fields[0].m_pSchemaType =
            pScope->FindType_FixedArray(pLayerType, 4, sizeof(TransitioningLayer_t), alignof(TransitioningLayer_t));
    }
};
static_assert(sizeof(CSequenceTransitioner2) == 0x1d8, "CSequenceTransitioner2 size");

// ============================================================================
// 7. server.dll:0x6e9ca0 (392 B) — CGameGibManager
// ============================================================================
struct GibListInit13 {
    uint64_t m_pMemory;         // +0x00
    uint64_t m_ullAllocGrow;    // +0x08
    uint16_t m_Head;            // +0x10
    uint16_t m_Tail;            // +0x12
    uint16_t m_FirstFree;       // +0x14
    uint16_t m_ElementCount;    // +0x16
    uint16_t m_NumAlloced;      // +0x18
    uint16_t m_LastAlloc;       // +0x1a
    uint64_t m_pElements;       // +0x20

    GibListInit13()
        : m_pMemory(0)
        , m_ullAllocGrow(0)
        , m_pElements(0)
    {
        m_NumAlloced = 0;
        m_LastAlloc = 0xffff;
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_FirstFree = 0xffff;
        m_ElementCount = 0;
    }
};
static_assert(sizeof(GibListInit13) == 0x28, "GibListInit13 size");

class CGameGibManager : public CBaseEntity {
public:
    GibListInit13 m_vecGibs;    // +0x440..+0x467
    int32_t m_nMaxGibs;         // +0x468
    CHandleInit13 m_nGibCountA; // +0x46c
    CHandleInit13 m_nGibCountB; // +0x470

    CGameGibManager() {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CGameGibManager>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Bitfield();
    }
};
static_assert(sizeof(CGameGibManager) == 0x478, "CGameGibManager size");

template void* SchemaVirtualClassOpsWithFieldTypes<CBreakable>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointSpotlight>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointEntityFinder>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CEconItemView>(int, void*, const void*);
template void* SchemaVirtualValueClassOpsWithFieldTypes<CSequenceTransitioner2>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CGameGibManager>(int, void*, const void*);
