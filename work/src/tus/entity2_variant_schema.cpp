// src: str (27 shipped Source 2 schema type names in server.dll:0xb3e8e0 & client.dll:0xa6ff40);
//      disasm server.dll:0xb3e8e0 (1319 B, 2-DLL twin client.dll:0xa6ff40 = 2638 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include).

#include "source2/entity2_variant_schema.h"

void Entity2_InitVariantSchemaTypes() {
    ISchemaSystemTypeScope* pScope = g_pSchemaSystem->FindTypeScopeForModule(GetEntity2SchemaModule());

    g_pVariantSchemaType_Void = pScope->FindType_DeclaredBuiltin(0);
    g_pVariantSchemaType_Char = pScope->FindType_DeclaredBuiltin(2);
    g_pVariantSchemaType_Int8 = pScope->FindType_DeclaredBuiltin(3);
    g_pVariantSchemaType_Int16 = pScope->FindType_DeclaredBuiltin(4);
    g_pVariantSchemaType_Int32 = pScope->FindType_DeclaredBuiltin(5);
    g_pVariantSchemaType_Int64 = pScope->FindType_DeclaredBuiltin(6);
    g_pVariantSchemaType_UInt8 = pScope->FindType_DeclaredBuiltin(7);
    g_pVariantSchemaType_UInt16 = pScope->FindType_DeclaredBuiltin(8);
    g_pVariantSchemaType_UInt32 = pScope->FindType_DeclaredBuiltin(9);
    g_pVariantSchemaType_UInt64 = pScope->FindType_DeclaredBuiltin(10);
    g_pVariantSchemaType_Float32 = pScope->FindType_DeclaredBuiltin(11);
    g_pVariantSchemaType_Float64 = pScope->FindType_DeclaredBuiltin(12);
    g_pVariantSchemaType_Bool = pScope->FindType_DeclaredBuiltin(13);

    g_pVariantSchemaType_Vector = pScope->FindType_Atomic("Vector", 12, 4);
    g_pVariantSchemaType_VectorAligned = pScope->FindType_Atomic("VectorAligned", 16, 16);
    g_pVariantSchemaType_Vector2D = pScope->FindType_Atomic("Vector2D", 8, 4);
    g_pVariantSchemaType_Vector4D = pScope->FindType_Atomic("Vector4D", 16, 4);
    g_pVariantSchemaType_QAngle = pScope->FindType_Atomic("QAngle", 12, 4);
    g_pVariantSchemaType_Quaternion = pScope->FindType_Atomic("Quaternion", 16, 4);
    g_pVariantSchemaType_RadianEuler = pScope->FindType_Atomic("RadianEuler", 12, 4);
    g_pVariantSchemaType_DegreeEuler = pScope->FindType_Atomic("DegreeEuler", 12, 4);
    g_pVariantSchemaType_VMatrix = pScope->FindType_Atomic("VMatrix", 64, 4);
    g_pVariantSchemaType_Matrix3x4 = pScope->FindType_Atomic("matrix3x4_t", 48, 4);
    g_pVariantSchemaType_Matrix3x4a = pScope->FindType_Atomic("matrix3x4a_t", 48, 16);
    g_pVariantSchemaType_CTransform = pScope->FindType_Atomic("CTransform", 32, 16);
    g_pVariantSchemaType_Color = pScope->FindType_Atomic("Color", 4, 1);
    g_pVariantSchemaType_UtlSymbolLarge = pScope->FindType_Atomic("CUtlSymbolLarge", 8, 8);
    g_pVariantSchemaType_UtlString = pScope->FindType_Atomic("CUtlString", 8, 8);
    g_pVariantSchemaType_UtlSymbol = pScope->FindType_Atomic("CUtlSymbol", 2, 2);
    g_pVariantSchemaType_UtlSymbolLarge2 = pScope->FindType_Atomic("CUtlSymbolLarge", 8, 8);
    g_pVariantSchemaType_UtlStringToken = pScope->FindType_Atomic("CUtlStringToken", 4, 4);
    g_pVariantSchemaType_Fltx4 = pScope->FindType_Atomic("fltx4", 16, 16);
    g_pVariantSchemaType_EntityIndex = pScope->FindType_Atomic("CEntityIndex", 4, 4);
    g_pVariantSchemaType_ChangeAccessor = pScope->FindType_DeclaredClass("ChangeAccessorFieldPathIndex_t");
    g_pVariantSchemaType_Uuid = pScope->FindType_Atomic("V_uuid_t", 16, 4);

    CSchemaType* pChar = pScope->FindType_DeclaredBuiltin(2);
    g_pVariantSchemaType_CharPtr = pScope->FindType_Ptr(pChar);

    CSchemaType* pEntCompHelper = pScope->FindType_DeclaredClass("CEntityComponentHelper");
    g_pVariantSchemaType_EntCompHelperPtr = pScope->FindType_Ptr(pEntCompHelper);

    CSchemaType* pEntCompInfo = pScope->FindType_DeclaredClass("EntComponentInfo_t");
    g_pVariantSchemaType_EntCompInfoPtr = pScope->FindType_Ptr(pEntCompInfo);

    CSchemaType* pEntIdentity = pScope->FindType_DeclaredClass("CEntityIdentity");
    g_pVariantSchemaType_EntIdentityPtr = pScope->FindType_Ptr(pEntIdentity);

    CSchemaType* pUuid = pScope->FindType_Atomic("V_uuid_t", 16, 4);
    g_pVariantSchemaType_UuidPtr = pScope->FindType_Ptr(pUuid);

    CSchemaType* pScriptComp = pScope->FindType_DeclaredClass("CScriptComponent");
    g_pVariantSchemaType_ScriptCompPtr = pScope->FindType_Ptr(pScriptComp);

    CSchemaType* pAlloc = pScope->FindType_DeclaredClass("CVariantDefaultAllocator");
    g_pVariantSchemaType_VariantBase = pScope->FindType_AtomicT("CVariantBase", 16, 8, pAlloc);

    g_pVariantSchemaType_EntCompInfo = pScope->FindType_DeclaredClass("EntComponentInfo_t");
}
