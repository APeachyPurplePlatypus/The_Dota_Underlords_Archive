// src: server.dll CDAC_Ability SchemaVirtualClassOpsWithFieldTypes Wave 10 (10 canonical 14.29.30148 funcs = 4,572 B):
//      0x394190 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Hobgen_Explosivo> (504 B)
//      0x18c6e0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_3star> (500 B)
//      0x18abc0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Earth_Spirit_Geomagnetic_Grip> (500 B)
//      0x3629f0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Anessix_SummonGolem> (484 B)
//      0x188060 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_FacelessVoid_Chronocube> (472 B)
//      0x181460 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Tiny_Toss> (472 B)
//      0x186f60 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_ShadowShamanVoodoo> (432 B)
//      0x18ce70 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Magnus_3star> (416 B)
//      0x1829d0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Mirana_Arrow> (416 B)
//      0x315dc0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Meepo_Poof> (376 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

class CDAC_NPC;
class CDAC_Modifier;

class CDAC_Ability {
public:
    CDAC_Ability(); // src: server.dll:0x0c9360
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CDAC_Ability() {}                                // slot 1 (+0x08)

    uint64_t m_aAbilityBase[(0x538 - 8) / 8];
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// 1. server.dll:0x394190 (504 B)
class CDAC_Ability_Hobgen_Explosivo : public CDAC_Ability {
public:
    int32_t m_nInitialHandle;           // +0x538
    CUtlVector<int32_t> m_vecProjectiles; // +0x540
    CUtlVector<int32_t> m_vecTargets;     // +0x558
    CUtlVector<int32_t> m_vecParticles;   // +0x570
    int32_t m_nParticleIndex;           // +0x588

    CDAC_Ability_Hobgen_Explosivo()
        : m_nInitialHandle(-1)
        , m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Hobgen_Explosivo>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_INT32);
        SchemaClassFieldStorage<CDAC_Ability_Hobgen_Explosivo>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Hobgen_Explosivo) == 0x590, "CDAC_Ability_Hobgen_Explosivo size");

// 2. server.dll:0x18c6e0 (500 B)
class CDAC_Ability_Viper_3star : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    int32_t m_nParticleIndex;   // +0x5b0

    CDAC_Ability_Viper_3star()
        : m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Viper_3star>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Viper_3star) == 0x5b8, "CDAC_Ability_Viper_3star size");

struct ParticleIndexInit_t {
    int32_t m_nIndex;
    ParticleIndexInit_t() : m_nIndex(-1) {}
};

// 3. server.dll:0x18abc0 (500 B)
class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip : public CDAC_Ability {
public:
    int32_t m_nUninit;                   // +0x538
    ParticleIndexInit_t m_nParticleIndex; // +0x53c
    CUtlVector<int32_t> m_vecA;          // +0x540
    CUtlVector<int32_t> m_vecB;          // +0x558
    CUtlVector<int32_t> m_vecC;          // +0x570
    CUtlVector<int32_t> m_vecD;          // +0x588
    CUtlVector<int32_t> m_vecE;          // +0x5a0

    CDAC_Ability_Earth_Spirit_Geomagnetic_Grip() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Earth_Spirit_Geomagnetic_Grip>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip) == 0x5b8, "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip size");

// 4. server.dll:0x3629f0 (484 B)
class CDAC_Ability_Anessix_SummonGolem : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CDAC_NPC* m_pGolem;         // +0x580
    bool m_bCanSummon;          // +0x588

    CDAC_Ability_Anessix_SummonGolem()
        : m_pGolem(nullptr)
        , m_bCanSummon(true)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElemType = pScope->FindType_DeclaredClass("CDAC_NPC");
        SchemaClassFieldStorage<CDAC_Ability_Anessix_SummonGolem>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pElemType);
    }
};
static_assert(sizeof(CDAC_Ability_Anessix_SummonGolem) == 0x590, "CDAC_Ability_Anessix_SummonGolem size");

// 5. server.dll:0x188060 (472 B)
class CDAC_Ability_FacelessVoid_Chronocube : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CDAC_Modifier* m_pModifier; // +0x580

    CDAC_Ability_FacelessVoid_Chronocube()
        : m_pModifier(nullptr)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElemType = pScope->FindType_DeclaredClass("CDAC_Modifier");
        SchemaClassFieldStorage<CDAC_Ability_FacelessVoid_Chronocube>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pElemType);
    }
};
static_assert(sizeof(CDAC_Ability_FacelessVoid_Chronocube) == 0x588, "CDAC_Ability_FacelessVoid_Chronocube size");

// 6. server.dll:0x181460 (472 B)
class CDAC_Ability_Tiny_Toss : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CDAC_NPC* m_pTossedTarget;  // +0x580

    CDAC_Ability_Tiny_Toss()
        : m_pTossedTarget(nullptr)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElemType = pScope->FindType_DeclaredClass("CDAC_NPC");
        SchemaClassFieldStorage<CDAC_Ability_Tiny_Toss>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pElemType);
    }
};
static_assert(sizeof(CDAC_Ability_Tiny_Toss) == 0x588, "CDAC_Ability_Tiny_Toss size");

// 7. server.dll:0x186f60 (432 B)
class CDAC_Ability_ShadowShamanVoodoo : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CDAC_NPC* m_pTarget;        // +0x568

    CDAC_Ability_ShadowShamanVoodoo()
        : m_pTarget(nullptr)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElemType = pScope->FindType_DeclaredClass("CDAC_NPC");
        SchemaClassFieldStorage<CDAC_Ability_ShadowShamanVoodoo>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pElemType);
    }
};
static_assert(sizeof(CDAC_Ability_ShadowShamanVoodoo) == 0x570, "CDAC_Ability_ShadowShamanVoodoo size");

// 8. server.dll:0x18ce70 (416 B)
class CDAC_Ability_Magnus_3star : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    int32_t m_nParticleIndex;   // +0x580

    CDAC_Ability_Magnus_3star()
        : m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Magnus_3star>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Magnus_3star) == 0x588, "CDAC_Ability_Magnus_3star size");

// 9. server.dll:0x1829d0 (416 B)
class CDAC_Mirana_Arrow : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    float m_vDirection[6];      // +0x580 (uninitialized vector/origin fields)
    int32_t m_nArrowHandle;     // +0x598

    CDAC_Mirana_Arrow()
        : m_nArrowHandle(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Mirana_Arrow>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_INT32);
    }
};
static_assert(sizeof(CDAC_Mirana_Arrow) == 0x5a0, "CDAC_Mirana_Arrow size");

// 10. server.dll:0x315dc0 (376 B)
class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    int32_t m_nParticleIndex;   // +0x568

    CDAC_Ability_Meepo_Poof()
        : m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Meepo_Poof>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Meepo_Poof) == 0x570, "CDAC_Ability_Meepo_Poof size");

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Hobgen_Explosivo>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_3star>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Earth_Spirit_Geomagnetic_Grip>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Anessix_SummonGolem>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_FacelessVoid_Chronocube>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Tiny_Toss>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_ShadowShamanVoodoo>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Magnus_3star>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Mirana_Arrow>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Meepo_Poof>(int, void*, const void*);
