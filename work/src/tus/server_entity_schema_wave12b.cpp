// src: server.dll SchemaVirtualClassOpsWithFieldTypes Wave 12b (2 canonical 14.29.30148 funcs = 1,228 B):
//      0x44a0c0 SchemaVirtualClassOpsWithFieldTypes<CTriggerLerpObject> (636 B)
//      0x444690 SchemaVirtualClassOpsWithFieldTypes<CPointTemplate> (592 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

struct CUtlSymbolLargeInit12b {
    const char* m_pString;
    CUtlSymbolLargeInit12b() : m_pString(nullptr) {}
};

struct CHandleInit12b {
    int32_t m_Index;
    CHandleInit12b() : m_Index(-1) {}
};

struct BoolFalseInit12b {
    bool m_Val;
    BoolFalseInit12b() : m_Val(false) {}
};

struct QwordZeroInit12b {
    uint32_t m_a;
    uint32_t m_b;
    QwordZeroInit12b() : m_a(0), m_b(0) {}
};

struct LerpConfigInit12b {
    int8_t m_hLerpTargetAttachment;
    float m_flLerpDuration;
    bool m_bLerpRestoreMoveType;
    bool m_bSingleLerpObject;

    LerpConfigInit12b()
        : m_hLerpTargetAttachment(0)
        , m_flLerpDuration(1.0f)
        , m_bLerpRestoreMoveType(false)
        , m_bSingleLerpObject(false)
    {}
};

class CBaseEntityW12b {
public:
    CBaseEntityW12b(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntityW12b() {}                             // slot 1 (+0x08)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityW12b) == 0x440, "CBaseEntityW12b size");

class CBaseTriggerW12b {
public:
    CBaseTriggerW12b(); // src: server.dll:0x96f050
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseTriggerW12b() {}                            // slot 1 (+0x08)

    uint64_t m_aTriggerFields[(0x7e0 - 8) / 8];
};
static_assert(sizeof(CBaseTriggerW12b) == 0x7e0, "CBaseTriggerW12b size");

// 1. server.dll:0x44a0c0 (636 B) — CTriggerLerpObject
struct lerpdata_t {
    uint32_t m_aFields[0x34 / 4];
};
static_assert(sizeof(lerpdata_t) == 0x34, "lerpdata_t size");

class CTriggerLerpObject : public CBaseTriggerW12b {
public:
    CUtlSymbolLargeInit12b m_iszLerpTarget;       // +0x7e0
    CHandleInit12b m_hLerpTarget;                 // +0x7e8
    int32_t m_nUninitTarget;                      // +0x7ec
    CUtlSymbolLargeInit12b m_iszLerpTargetAttach; // +0x7f0
    LerpConfigInit12b m_lerpConfig;               // +0x7f8..+0x803
    CUtlVector<lerpdata_t> m_vecLerpingObjects;   // +0x808..+0x81f
    CUtlSymbolLargeInit12b m_iszLerpEffect;       // +0x820
    CUtlSymbolLargeInit12b m_iszLerpSound;        // +0x828
    CEntityIOOutput m_OnLerpStarted;              // +0x830..+0x857
    CEntityIOOutput m_OnLerpFinished;             // +0x858..+0x87f

    CTriggerLerpObject() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pLerpType = pScope->FindType_DeclaredClass("lerpdata_t");
        SchemaClassFieldStorage<CTriggerLerpObject>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<lerpdata_t>), alignof(CUtlVector<lerpdata_t>),
                sizeof(lerpdata_t), pLerpType,
                &CSchemaUtlVectorManipulator<CUtlVector<lerpdata_t>, lerpdata_t>::s_Manipulator);
    }
};
static_assert(sizeof(CTriggerLerpObject) == 0x880, "CTriggerLerpObject size");

// 2. server.dll:0x444690 (592 B) — CPointTemplate
class CPointTemplate : public CBaseEntityW12b {
public:
    CUtlSymbolLargeInit12b m_iszWorldName;       // +0x440
    CUtlSymbolLargeInit12b m_iszSource2Name;     // +0x448
    CUtlSymbolLargeInit12b m_iszEntityFilter;    // +0x450
    int32_t m_nClientOnlyEntityBehavior;         // +0x458
    bool m_bTimeoutEnabled;                      // +0x45c
    CEntityIOOutput m_OnEntitySpawned;           // +0x460..+0x487
    int32_t m_nOwnerSpawnGroupType;              // +0x488
    QwordZeroInit12b m_timeoutAndFlags;          // +0x48c..+0x493
    int32_t m_nReserved;                         // +0x494
    uint64_t m_pTemplateCallbackA;               // +0x498
    uint64_t m_pTemplateCallbackB;               // +0x4a0
    int32_t m_nCreatedCount;                     // +0x4a8
    uint64_t m_pCreatedMemory;                   // +0x4b0
    uint64_t m_ullCreatedAllocGrow;              // +0x4b8
    uint64_t m_pSpawnCallbackA;                  // +0x4c0
    uint64_t m_pSpawnCallbackB;                  // +0x4c8

    CPointTemplate()
    {
        m_bTimeoutEnabled = false;
        m_pTemplateCallbackA = 0;
        m_pTemplateCallbackB = 0;
        m_nCreatedCount = 0;
        m_pCreatedMemory = 0;
        m_ullCreatedAllocGrow = 0;
        m_nClientOnlyEntityBehavior = 0;
        m_nOwnerSpawnGroupType = 0;
        m_pSpawnCallbackA = 0;
        m_pSpawnCallbackB = 0;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CPointTemplate>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PointTemplateClientOnlyEntityBehavior_t");
        SchemaClassFieldStorage<CPointTemplate>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PointTemplateOwnerSpawnGroupType_t");
    }
};
static_assert(sizeof(CPointTemplate) == 0x4d0, "CPointTemplate size");

template void* SchemaVirtualClassOpsWithFieldTypes<CTriggerLerpObject>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointTemplate>(int, void*, const void*);
