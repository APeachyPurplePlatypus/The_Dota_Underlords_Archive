// src: RTTI (.?AVCParticleSystem@@), str "Vector", "CBaseEntity", "CHandle", "CUtlSymbolLarge",
//      schema CParticleSystem (sizeof 0xa98, base CBaseModelEntity 0x638); server.dll:0x440e50 (452 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/resource_strong_handle.h"
#include "source2/schemasystem/schema_class_binding.h"

class CParticleSystem : public CBaseModelEntity {
public:
    typedef CParticleSystem ThisClass;

    CParticleSystem(); // src: server.dll:0x762a30

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pVec = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<CParticleSystem>::s_Fields[0].m_pSchemaType =
            pScope->FindType_FixedArray(pVec, 4, sizeof(Vector), alignof(Vector));

        CSchemaType* pU8 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
        SchemaClassFieldStorage<CParticleSystem>::s_Fields[1].m_pSchemaType =
            pScope->FindType_FixedArray(pU8, 4, sizeof(uint8_t), alignof(uint8_t));

        CSchemaType* pEnt = pScope->FindType_DeclaredClass("CBaseEntity");
        CSchemaType* pHandle = pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CBaseEntity>), alignof(CHandle<CBaseEntity>), pEnt);
        SchemaClassFieldStorage<CParticleSystem>::s_Fields[2].m_pSchemaType =
            pScope->FindType_FixedArray(pHandle, 64, sizeof(CHandle<CBaseEntity>), alignof(CHandle<CBaseEntity>));

        CSchemaType* pSym = pScope->FindType_Atomic("CUtlSymbolLarge", sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
        SchemaClassFieldStorage<CParticleSystem>::s_Fields[6].m_pSchemaType =
            pScope->FindType_FixedArray(pSym, 64, sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
    }

    char m_szSnapshotFileName[260];                                             // +0x638
    CNetworkVar(bool, m_bActive);                                               // +0x73c
    CNetworkVar(int, m_nStopType);                                              // +0x740
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_iEffectIndex; // +0x748
    CNetworkVar(float, m_flStartTime);                                          // +0x750
    Vector m_vServerControlPoints[4];                                           // +0x754
    uint8_t m_iServerControlPointAssignments[4];                                // +0x784
    CBaseHandle m_hControlPointEnts[64];                                        // +0x788
    bool m_bNoSave;                                                             // +0x888
    bool m_bStartActive;                                                        // +0x889
    CUtlSymbolLarge m_iszEffectName;                                            // +0x890
    CUtlSymbolLarge m_iszControlPointNames[64];                                 // +0x898
};
static_assert(sizeof(CParticleSystem) == 0xa98, "CParticleSystem size");

template void* SchemaVirtualClassOpsWithFieldTypes<CParticleSystem>(int, void*, const void*);
