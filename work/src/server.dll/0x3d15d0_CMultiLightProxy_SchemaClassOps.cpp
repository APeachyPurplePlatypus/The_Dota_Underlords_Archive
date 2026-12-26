// src: RTTI (.?AVCMultiLightProxy@@), str "CLightEntity", "CHandle", "CUtlVector",
//      schema CMultiLightProxy (sizeof 0x480, base CBaseEntity 0x440); server.dll:0x3d15d0 (480 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CLightEntity;

class CMultiLightProxy : public CBaseEntity {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0 (+0x00)
    virtual ~CMultiLightProxy() override;                          // slot 1 (+0x08)

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pLight = pScope->FindType_DeclaredClass("CLightEntity");
        CSchemaType* pHandle = pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CLightEntity>), alignof(CHandle<CLightEntity>), pLight);
        SchemaClassFieldStorage<CMultiLightProxy>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<CHandle<CLightEntity>>),
                alignof(CUtlVector<CHandle<CLightEntity>>),
                sizeof(CHandle<CLightEntity>),
                pHandle,
                &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CLightEntity>>, CHandle<CLightEntity>>::s_Manipulator);
    }

    CUtlSymbolLarge m_iszLightNameFilter;            // +0x440
    CUtlSymbolLarge m_iszLightClassFilter;           // +0x448
    float m_flLightRadiusFilter;                     // +0x450
    float m_flBrightnessDelta;                       // +0x454
    bool m_bPerformScreenFade;                       // +0x458
    float m_flTargetBrightnessMultiplier;            // +0x45c
    float m_flCurrentBrightnessMultiplier;           // +0x460
    CUtlVector<CHandle<CLightEntity>> m_vecLights;   // +0x468
};
static_assert(offsetof(CMultiLightProxy, m_iszLightNameFilter) == 0x440, "m_iszLightNameFilter");
static_assert(offsetof(CMultiLightProxy, m_vecLights) == 0x468, "m_vecLights");
static_assert(sizeof(CMultiLightProxy) == 0x480, "CMultiLightProxy size");

template void* SchemaVirtualClassOpsWithFieldTypes<CMultiLightProxy>(int, void*, const void*);
