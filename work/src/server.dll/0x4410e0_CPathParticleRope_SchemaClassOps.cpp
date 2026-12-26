// src: RTTI (.?AVCPathParticleRope@@), str "Vector", "CUtlVector",
//      schema CPathParticleRope (sizeof 0x520, base CBaseEntity 0x440); server.dll:0x4410e0 (692 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/resource_strong_handle.h"
#include "source2/schemasystem/schema_class_binding.h"

struct InfoForResourceTypeIParticleSystemDefinition;

class CPathParticleRope : public CBaseEntity {
public:
    CPathParticleRope(); // src: server.dll:0x764bb0

    bool m_bStartActive;                                                        // +0x440
    float m_flMaxSimulationTime;                                                // +0x444
    CUtlSymbolLarge m_iszEffectName;                                            // +0x448
    CUtlVector<CUtlSymbolLarge> m_PathNodes_Name;                               // +0x450
    float m_flParticleSpacing;                                                  // +0x468
    float m_flSlack;                                                            // +0x46c
    float m_flRadius;                                                           // +0x470
    uint32_t m_ColorTint;                                                       // +0x474
    int32_t m_nEffectState;                                                     // +0x478
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_iEffectIndex; // +0x480
    CUtlVector<Vector> m_PathNodes_Position;                                    // +0x488
    CUtlVector<Vector> m_PathNodes_TangentIn;                                   // +0x4a0
    CUtlVector<Vector> m_PathNodes_TangentOut;                                  // +0x4b8
    CUtlVector<Vector> m_PathNodes_Color;                                       // +0x4d0
    CUtlVector<bool> m_PathNodes_PinEnabled;                                    // +0x4e8
    CUtlVector<float> m_PathNodes_RadiusScale;                                  // +0x500
    int32_t m_nPathNodeCount;                                                   // +0x518 (src: guess, zeroed in 0x764bb0)
};
static_assert(offsetof(CPathParticleRope, m_PathNodes_Position) == 0x488, "m_PathNodes_Position");
static_assert(offsetof(CPathParticleRope, m_PathNodes_RadiusScale) == 0x500, "m_PathNodes_RadiusScale");
static_assert(sizeof(CPathParticleRope) == 0x520, "CPathParticleRope size");

// src: guess - generated schema class ops for CPathParticleRope (ops 0, 2..6)
void* CPathParticleRope_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;

        CSchemaType* pVec0 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[10].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec0,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec1 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[11].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec1,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec2 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[12].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec2,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec3 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[13].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec3,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pBool = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_BOOL);
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[14].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<bool>), alignof(CUtlVector<bool>), sizeof(bool), pBool,
                &CSchemaUtlVectorManipulator<CUtlVector<bool>, bool>::s_Manipulator);

        CSchemaType* pFloat = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
        SchemaClassFieldStorage<CPathParticleRope>::s_Fields[15].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<float>), alignof(CUtlVector<float>), sizeof(float), pFloat,
                &CSchemaUtlVectorManipulator<CUtlVector<float>, float>::s_Manipulator);

        return pDst;
    }
    case 2:
        return SchemaClassNew<CPathParticleRope>();
    case 3:
        delete static_cast<CPathParticleRope*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<CPathParticleRope>(pDst);
    case 5:
        static_cast<CPathParticleRope*>(pDst)->~CPathParticleRope();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CPathParticleRope*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
