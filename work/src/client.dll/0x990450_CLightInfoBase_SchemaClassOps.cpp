// src: RTTI .?AVCLightInfoBase@@; schema CLightInfoBase (sizeof 0x3f8) in work/schemas/client.dll.json;
//      str "Color", "Vector", "QAngle", "CStrongHandle", "InfoForResourceTypeIMaterial2".
// client.dll:0x990450 (2,328 B): schema class ops of CLightInfoBase (ops 0..6). Constructor 0x982720 (called with a null
// owner) and copy assignment 0x990d70 are out of line; ops 3 / 5 destroy through the virtual destructor of slot 3;
// op 6 is the virtual binding of slot 11. Op 0 registers the 38 two-element arrays of the class, one
// FindType_FixedArray(element, 2, size, alignment) per field, each with its own element lookup.
#include "source2/client_light_info_base.h"
#include "source2/schemasystem/schema_class_binding.h"

// The registration body is expanded into op 0 although it has 77 type-scope calls (same form and evidence as
// C_BaseEntity, client.dll:0x2fda40).
// noinline: forceinline, expanded in op 0 of the class ops function (client.dll 0x990450)
__forceinline void CLightInfoBase::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CLightInfoBase> Fields_t;
    typedef CStrongHandle<InfoForResourceTypeIMaterial2> MaterialHandle_t;
    CSchemaType* p1 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_FixedArray(p1, 2, sizeof(Color), alignof(Color)); // m_Color
    CSchemaType* p2 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_FixedArray(p2, 2, sizeof(float), alignof(float)); // m_LightScale
    CSchemaType* p3 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[3].m_pSchemaType = pScope->FindType_FixedArray(p3, 2, sizeof(Color), alignof(Color)); // m_HeroColor
    CSchemaType* p4 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[4].m_pSchemaType = pScope->FindType_FixedArray(p4, 2, sizeof(float), alignof(float)); // m_HeroLightScale
    CSchemaType* p5 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_FixedArray(p5, 2, sizeof(Color), alignof(Color)); // m_AOGradientBottomColor
    CSchemaType* p6 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[10].m_pSchemaType = pScope->FindType_FixedArray(p6, 2, sizeof(Color), alignof(Color)); // m_AmbientColor
    CSchemaType* p7 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[11].m_pSchemaType = pScope->FindType_FixedArray(p7, 2, sizeof(float), alignof(float)); // m_AmbientScale
    CSchemaType* p8 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[12].m_pSchemaType = pScope->FindType_FixedArray(p8, 2, sizeof(Color), alignof(Color)); // m_ShadowColor
    CSchemaType* p9 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[13].m_pSchemaType = pScope->FindType_FixedArray(p9, 2, sizeof(Color), alignof(Color)); // m_ShadowSecondaryColor
    CSchemaType* p10 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[14].m_pSchemaType = pScope->FindType_FixedArray(p10, 2, sizeof(float), alignof(float)); // m_ShadowScale
    CSchemaType* p11 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[15].m_pSchemaType = pScope->FindType_FixedArray(p11, 2, sizeof(float), alignof(float)); // m_ShadowGroundScale
    CSchemaType* p12 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[16].m_pSchemaType = pScope->FindType_FixedArray(p12, 2, sizeof(Color), alignof(Color)); // m_SpecularColor
    CSchemaType* p13 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[17].m_pSchemaType = pScope->FindType_FixedArray(p13, 2, sizeof(float), alignof(float)); // m_flSpecularPower
    CSchemaType* p14 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[18].m_pSchemaType = pScope->FindType_FixedArray(p14, 2, sizeof(float), alignof(float)); // m_flSpecularIndependence
    CSchemaType* p15 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[19].m_pSchemaType = pScope->FindType_FixedArray(p15, 2, sizeof(Vector), alignof(Vector)); // m_SpecularDirection
    CSchemaType* p16 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[20].m_pSchemaType = pScope->FindType_FixedArray(p16, 2, sizeof(Vector), alignof(Vector)); // m_InspectorSpecularDirection
    CSchemaType* p17 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[21].m_pSchemaType = pScope->FindType_FixedArray(p17, 2, sizeof(Vector), alignof(Vector)); // m_LightDirection
    CSchemaType* p18 = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    Fields_t::s_Fields[22].m_pSchemaType = pScope->FindType_FixedArray(p18, 2, sizeof(Vector), alignof(Vector)); // m_AmbientDirection
    CSchemaType* p19 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[23].m_pSchemaType = pScope->FindType_FixedArray(p19, 2, sizeof(Color), alignof(Color)); // m_FogColor
    CSchemaType* p20 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[24].m_pSchemaType = pScope->FindType_FixedArray(p20, 2, sizeof(float), alignof(float)); // m_FogStart
    CSchemaType* p21 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[25].m_pSchemaType = pScope->FindType_FixedArray(p21, 2, sizeof(float), alignof(float)); // m_FogEnd
    CSchemaType* p22 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[26].m_pSchemaType = pScope->FindType_FixedArray(p22, 2, sizeof(float), alignof(float)); // m_HeightFogValue
    CSchemaType* p23 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[27].m_pSchemaType = pScope->FindType_FixedArray(p23, 2, sizeof(Color), alignof(Color)); // m_HeightFogColor
    CSchemaType* p24 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[28].m_pSchemaType = pScope->FindType_FixedArray(p24, 2, sizeof(float), alignof(float)); // m_FoWDarkness
    CSchemaType* p25 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[29].m_pSchemaType = pScope->FindType_FixedArray(p25, 2, sizeof(float), alignof(float)); // m_FoWColorR
    CSchemaType* p26 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[30].m_pSchemaType = pScope->FindType_FixedArray(p26, 2, sizeof(float), alignof(float)); // m_FoWColorG
    CSchemaType* p27 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[31].m_pSchemaType = pScope->FindType_FixedArray(p27, 2, sizeof(float), alignof(float)); // m_FoWColorB
    CSchemaType* p28 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[32].m_pSchemaType = pScope->FindType_FixedArray(p28, 2, sizeof(Color), alignof(Color)); // m_InspectorViewFogColor
    CSchemaType* p29 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[34].m_pSchemaType = pScope->FindType_FixedArray(p29, 2, sizeof(float), alignof(float)); // m_flWindAmount
    CSchemaType* p30 = pScope->FindType_Atomic("QAngle", sizeof(QAngle), alignof(QAngle));
    Fields_t::s_Fields[43].m_pSchemaType = pScope->FindType_FixedArray(p30, 2, sizeof(QAngle), alignof(QAngle)); // m_skyboxAngle
    CSchemaType* p31 = pScope->FindType_DeclaredClass("InfoForResourceTypeIMaterial2");
    CSchemaType* p32 = pScope->FindType_AtomicT("CStrongHandle", sizeof(MaterialHandle_t), alignof(MaterialHandle_t), p31);
    Fields_t::s_Fields[44].m_pSchemaType = pScope->FindType_FixedArray(p32, 2, sizeof(MaterialHandle_t), alignof(MaterialHandle_t)); // m_hSkyboxMaterial
    CSchemaType* p33 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[45].m_pSchemaType = pScope->FindType_FixedArray(p33, 2, sizeof(Color), alignof(Color)); // m_vSkyboxTintColor
    CSchemaType* p34 = pScope->FindType_Atomic("Color", sizeof(Color), alignof(Color));
    Fields_t::s_Fields[52].m_pSchemaType = pScope->FindType_FixedArray(p34, 2, sizeof(Color), alignof(Color)); // m_vHeightFogColor
    CSchemaType* p35 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[54].m_pSchemaType = pScope->FindType_FixedArray(p35, 2, sizeof(float), alignof(float)); // m_flFogDensity
    CSchemaType* p36 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[59].m_pSchemaType = pScope->FindType_FixedArray(p36, 2, sizeof(float), alignof(float)); // m_flFoglayer0ScrollU
    CSchemaType* p37 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[60].m_pSchemaType = pScope->FindType_FixedArray(p37, 2, sizeof(float), alignof(float)); // m_flFoglayer0ScrollV
    CSchemaType* p38 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[64].m_pSchemaType = pScope->FindType_FixedArray(p38, 2, sizeof(float), alignof(float)); // m_flFoglayer1ScrollU
    CSchemaType* p39 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_FLOAT32);
    Fields_t::s_Fields[65].m_pSchemaType = pScope->FindType_FixedArray(p39, 2, sizeof(float), alignof(float)); // m_flFoglayer1ScrollV
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CLightInfoBase>(int, void*, const void*);
