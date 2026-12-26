// src: RTTI (.?AVC_PathParticleRope@@), str "Vector", "CUtlVector",
//      schema C_PathParticleRope (sizeof 0x5e0, base C_BaseEntity 0x4d8); client.dll:0x30fdb0 (692 B, 3 chunks)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/client_dac_worldparticles.h"
#include "source2/resource_strong_handle.h"
#include "source2/schemasystem/schema_class_binding.h"

struct InfoForResourceTypeIParticleSystemDefinition;

class C_PathParticleRope : public C_BaseEntity {
public:
    C_PathParticleRope(); // src: client.dll:0x740c80

    bool m_bStartActive;                                                        // +0x4d8
    float m_flMaxSimulationTime;                                                // +0x4dc
    CUtlSymbolLarge m_iszEffectName;                                            // +0x4e0
    CUtlVector<CUtlSymbolLarge> m_PathNodes_Name;                               // +0x4e8
    float m_flParticleSpacing;                                                  // +0x500
    float m_flSlack;                                                            // +0x504
    float m_flRadius;                                                           // +0x508
    uint32_t m_ColorTint;                                                       // +0x50c
    int32_t m_nEffectState;                                                     // +0x510
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_iEffectIndex; // +0x518
    CUtlVector<Vector> m_PathNodes_Position;                                    // +0x520
    CUtlVector<Vector> m_PathNodes_TangentIn;                                   // +0x538
    CUtlVector<Vector> m_PathNodes_TangentOut;                                  // +0x550
    CUtlVector<Vector> m_PathNodes_Color;                                       // +0x568
    CUtlVector<bool> m_PathNodes_PinEnabled;                                    // +0x580
    CUtlVector<float> m_PathNodes_RadiusScale;                                  // +0x598
    int32_t m_nPathNodeCount;                                                   // +0x5b0 (src: guess, zeroed in 0x740c80)
    bool m_bEffectDirty;                                                        // +0x5b4 (src: guess, zeroed in 0x740c80)
    CDacWpParticleLink m_pEffect;                                               // +0x5b8 (src: guess, self-linked in 0x740c80)
    void* m_pRopeParticles;                                                     // +0x5d8 (src: guess, zeroed in 0x740c80)
};
static_assert(offsetof(C_PathParticleRope, m_PathNodes_Position) == 0x520, "m_PathNodes_Position");
static_assert(offsetof(C_PathParticleRope, m_PathNodes_RadiusScale) == 0x598, "m_PathNodes_RadiusScale");
static_assert(sizeof(C_PathParticleRope) == 0x5e0, "C_PathParticleRope size");

// src: guess - generated schema class ops for C_PathParticleRope (ops 0, 2..6)
void* C_PathParticleRope_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;

        CSchemaType* pVec0 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[10].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec0,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec1 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[11].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec1,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec2 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[12].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec2,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pVec3 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[13].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVec3,
                &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);

        CSchemaType* pBool = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_BOOL);
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[14].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<bool>), alignof(CUtlVector<bool>), sizeof(bool), pBool,
                &CSchemaUtlVectorManipulator<CUtlVector<bool>, bool>::s_Manipulator);

        CSchemaType* pFloat = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
        SchemaClassFieldStorage<C_PathParticleRope>::s_Fields[15].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<float>), alignof(CUtlVector<float>), sizeof(float), pFloat,
                &CSchemaUtlVectorManipulator<CUtlVector<float>, float>::s_Manipulator);

        return pDst;
    }
    case 2:
        return SchemaClassNew<C_PathParticleRope>();
    case 3:
        delete static_cast<C_PathParticleRope*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<C_PathParticleRope>(pDst);
    case 5:
        static_cast<C_PathParticleRope*>(pDst)->~C_PathParticleRope();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<C_PathParticleRope*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
