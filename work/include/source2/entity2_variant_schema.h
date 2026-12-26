#pragma once
// src: str ("Vector", "VectorAligned", "Vector2D", "Vector4D", "QAngle", "Quaternion", "RadianEuler",
//           "DegreeEuler", "VMatrix", "matrix3x4_t", "matrix3x4a_t", "CTransform", "Color",
//           "CUtlSymbolLarge", "CUtlString", "CUtlSymbol", "CUtlStringToken", "fltx4",
//           "CEntityIndex", "ChangeAccessorFieldPathIndex_t", "V_uuid_t", "CEntityComponentHelper",
//           "EntComponentInfo_t", "CEntityIdentity", "CScriptComponent", "CVariantDefaultAllocator",
//           "CVariantBase" in server.dll:0xb3e8e0 & client.dll:0xa6ff40);
//      disasm server.dll:0xb3e8e0 (1319 B), client.dll:0xa6ff40 (1319 B).
// Standalone Source 2 entity2 ISchemaSystem / ISchemaSystemTypeScope variant-type registration header.

#include <stddef.h>
#include <stdint.h>

#include "schemasystem/schemasystem.h" // ISchemaSystemTypeScope, ISchemaSystem, g_pSchemaSystem (one canonical definition)

extern const char* GetEntity2SchemaModule();  // src: server.dll:0x993460

// Global table of 43 CVariant schema types (server.dll:0x1253bd0..0x1253d20)
extern CSchemaType* g_pVariantSchemaType_Void;           // +0x000
extern CSchemaType* g_pVariantSchemaType_Char;           // +0x008
extern CSchemaType* g_pVariantSchemaType_Int8;           // +0x010
extern CSchemaType* g_pVariantSchemaType_Int16;          // +0x018
extern CSchemaType* g_pVariantSchemaType_Int32;          // +0x020
extern CSchemaType* g_pVariantSchemaType_Int64;          // +0x028
extern CSchemaType* g_pVariantSchemaType_UInt8;          // +0x030
extern CSchemaType* g_pVariantSchemaType_UInt16;         // +0x038
extern CSchemaType* g_pVariantSchemaType_UInt32;         // +0x040
extern CSchemaType* g_pVariantSchemaType_UInt64;         // +0x048
extern CSchemaType* g_pVariantSchemaType_Float32;        // +0x050
extern CSchemaType* g_pVariantSchemaType_Float64;        // +0x058
extern CSchemaType* g_pVariantSchemaType_Bool;           // +0x060
extern CSchemaType* g_pVariantSchemaType_Vector;         // +0x068
extern CSchemaType* g_pVariantSchemaType_VectorAligned;  // +0x070
extern CSchemaType* g_pVariantSchemaType_Vector2D;       // +0x078
extern CSchemaType* g_pVariantSchemaType_Vector4D;       // +0x080
extern CSchemaType* g_pVariantSchemaType_QAngle;         // +0x088
extern CSchemaType* g_pVariantSchemaType_Quaternion;     // +0x090
extern CSchemaType* g_pVariantSchemaType_RadianEuler;    // +0x098
extern CSchemaType* g_pVariantSchemaType_DegreeEuler;    // +0x0a0
extern CSchemaType* g_pVariantSchemaType_VMatrix;        // +0x0a8
extern CSchemaType* g_pVariantSchemaType_Matrix3x4;      // +0x0b0
extern CSchemaType* g_pVariantSchemaType_Matrix3x4a;     // +0x0b8
extern CSchemaType* g_pVariantSchemaType_CTransform;     // +0x0c0
extern CSchemaType* g_pVariantSchemaType_Color;          // +0x0c8
extern CSchemaType* g_pVariantSchemaType_UtlSymbolLarge; // +0x0d0
extern CSchemaType* g_pVariantSchemaType_UtlString;      // +0x0d8
extern CSchemaType* g_pVariantSchemaType_UtlSymbol;      // +0x0e0
extern CSchemaType* g_pVariantSchemaType_UtlSymbolLarge2;// +0x0e8
extern CSchemaType* g_pVariantSchemaType_UtlStringToken; // +0x0f0
extern CSchemaType* g_pVariantSchemaType_Fltx4;          // +0x0f8
extern CSchemaType* g_pVariantSchemaType_EntityIndex;    // +0x100
extern CSchemaType* g_pVariantSchemaType_ChangeAccessor; // +0x108
extern CSchemaType* g_pVariantSchemaType_Uuid;           // +0x110
extern CSchemaType* g_pVariantSchemaType_CharPtr;        // +0x118
extern CSchemaType* g_pVariantSchemaType_EntCompHelperPtr; // +0x120
extern CSchemaType* g_pVariantSchemaType_EntCompInfoPtr; // +0x128
extern CSchemaType* g_pVariantSchemaType_EntIdentityPtr; // +0x130
extern CSchemaType* g_pVariantSchemaType_UuidPtr;        // +0x138
extern CSchemaType* g_pVariantSchemaType_ScriptCompPtr;  // +0x140
extern CSchemaType* g_pVariantSchemaType_VariantBase;    // +0x148
extern CSchemaType* g_pVariantSchemaType_EntCompInfo;    // +0x150

void Entity2_InitVariantSchemaTypes();
