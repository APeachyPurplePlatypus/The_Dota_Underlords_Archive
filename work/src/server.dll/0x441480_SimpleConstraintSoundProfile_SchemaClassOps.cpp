// src: str "SimpleConstraintSoundProfile::SimpleConstraintsSoundProfileKeypoints_t",
//      schema SimpleConstraintSoundProfile (sizeof 0x20); server.dll:0x441480 (372 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/schemasystem/schema_class_binding.h"

class SimpleConstraintSoundProfile {
public:
    enum SimpleConstraintsSoundProfileKeypoints_t : int32_t {
        kMIN_THRESHOLD = 0,
        kMIN_FULL = 1,
        kHIGHWATER = 2,
    };

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)

    SimpleConstraintsSoundProfileKeypoints_t eKeypoints; // +0x08
    float m_keyPoints[2];                                // +0x0c
    float m_reversalSoundThresholds[3];                  // +0x14

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<SimpleConstraintSoundProfile>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("SimpleConstraintSoundProfile::SimpleConstraintsSoundProfileKeypoints_t");
        CSchemaType* pFloat0 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
        SchemaClassFieldStorage<SimpleConstraintSoundProfile>::s_Fields[1].m_pSchemaType =
            pScope->FindType_FixedArray(pFloat0, 2, sizeof(float), alignof(float));
        CSchemaType* pFloat1 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
        SchemaClassFieldStorage<SimpleConstraintSoundProfile>::s_Fields[2].m_pSchemaType =
            pScope->FindType_FixedArray(pFloat1, 3, sizeof(float), alignof(float));
    }
};
static_assert(offsetof(SimpleConstraintSoundProfile, eKeypoints) == 0x08, "eKeypoints");
static_assert(offsetof(SimpleConstraintSoundProfile, m_keyPoints) == 0x0c, "m_keyPoints");
static_assert(offsetof(SimpleConstraintSoundProfile, m_reversalSoundThresholds) == 0x14, "m_reversalSoundThresholds");
static_assert(sizeof(SimpleConstraintSoundProfile) == 0x20, "SimpleConstraintSoundProfile size");

template void* SchemaVirtualValueClassOpsWithFieldTypes<SimpleConstraintSoundProfile>(int, void*, const void*);
