// host.dll:0x1f03e0 (979 B) - CSchemaSystem::FindTypeScopeForModule("host.dll") type cache init
// src: guess - initializes host.dll schema built-in, atomic, and EngineLoopState_t type pointers
#include <stdint.h>

class CSchemaType;

// src: str "host.dll", "Vector", "EngineLoopState_t" (vtable offsets verified at host.dll:0x1f03e0..0x1f07b3)
class ISchemaTypeScopeHost {
public:
    virtual void Slot0() = 0;                                                                   // +0x00
    virtual void Slot1() = 0;                                                                   // +0x08
    virtual void Slot2() = 0;                                                                   // +0x10
    virtual void Slot3() = 0;                                                                   // +0x18
    virtual void Slot4() = 0;                                                                   // +0x20
    virtual CSchemaType* FindBuiltinType(uint32_t eBuiltinType) = 0;                            // +0x28 (slot 5)
    virtual void Slot6() = 0;                                                                   // +0x30
    virtual CSchemaType* FindAtomicType(const char* pszName, uint16_t nSize, uint8_t nAlign) = 0; // +0x38 (slot 7)
    virtual void Slot8() = 0;                                                                   // +0x40
    virtual void Slot9() = 0;                                                                   // +0x48
    virtual void Slot10() = 0;                                                                  // +0x50
    virtual void Slot11() = 0;                                                                  // +0x58
    virtual CSchemaType* FindDeclaredClass(const char* pszName) = 0;                            // +0x60 (slot 12)
};

// src: guess - host.dll global schema system pointer at 0x3a7d90 (slot 12 = +0x60 FindTypeScopeForModule)
class ISchemaSystemHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual ISchemaTypeScopeHost* FindTypeScopeForModule(const char* pszModule) = 0;            // +0x60 (slot 12)
};

ISchemaSystemHost* g_pSchemaSystemHost = nullptr; // host.dll:0x3a7d90

CSchemaType* g_pSchemaType_Void = nullptr;             // 0x3b5a00
CSchemaType* g_pSchemaType_Float32 = nullptr;          // 0x3b5a08
CSchemaType* g_pSchemaType_Float64 = nullptr;          // 0x3b5a10
CSchemaType* g_pSchemaType_Int8 = nullptr;             // 0x3b5a18
CSchemaType* g_pSchemaType_Int16 = nullptr;            // 0x3b5a20
CSchemaType* g_pSchemaType_Int32 = nullptr;            // 0x3b5a28
CSchemaType* g_pSchemaType_Int64 = nullptr;            // 0x3b5a30
CSchemaType* g_pSchemaType_Uint8 = nullptr;            // 0x3b5a38
CSchemaType* g_pSchemaType_Uint16 = nullptr;           // 0x3b5a40
CSchemaType* g_pSchemaType_Uint32 = nullptr;           // 0x3b5a48
CSchemaType* g_pSchemaType_Uint64 = nullptr;           // 0x3b5a50
CSchemaType* g_pSchemaType_Bool = nullptr;             // 0x3b5a58
CSchemaType* g_pSchemaType_Char = nullptr;             // 0x3b5a60
CSchemaType* g_pSchemaType_Vector = nullptr;           // 0x3b5a68
CSchemaType* g_pSchemaType_VectorAligned = nullptr;    // 0x3b5a70
CSchemaType* g_pSchemaType_Vector2D = nullptr;         // 0x3b5a78
CSchemaType* g_pSchemaType_Vector4D = nullptr;         // 0x3b5a80
CSchemaType* g_pSchemaType_QAngle = nullptr;           // 0x3b5a88
CSchemaType* g_pSchemaType_Quaternion = nullptr;       // 0x3b5a90
CSchemaType* g_pSchemaType_RadianEuler = nullptr;      // 0x3b5a98
CSchemaType* g_pSchemaType_DegreeEuler = nullptr;      // 0x3b5aa0
CSchemaType* g_pSchemaType_VMatrix = nullptr;          // 0x3b5aa8
CSchemaType* g_pSchemaType_Matrix3x4 = nullptr;        // 0x3b5ab0
CSchemaType* g_pSchemaType_Matrix3x4a = nullptr;       // 0x3b5ab8
CSchemaType* g_pSchemaType_CTransform = nullptr;       // 0x3b5ac0
CSchemaType* g_pSchemaType_Color = nullptr;            // 0x3b5ac8
CSchemaType* g_pSchemaType_CUtlSymbolLargeA = nullptr; // 0x3b5ad0
CSchemaType* g_pSchemaType_CUtlString = nullptr;       // 0x3b5ad8
CSchemaType* g_pSchemaType_CUtlSymbol = nullptr;       // 0x3b5ae0
CSchemaType* g_pSchemaType_CUtlSymbolLargeB = nullptr; // 0x3b5ae8
CSchemaType* g_pSchemaType_CUtlStringToken = nullptr;  // 0x3b5af0
CSchemaType* g_pSchemaType_Fltx4 = nullptr;            // 0x3b5af8
CSchemaType* g_pSchemaType_CEntityIndex = nullptr;     // 0x3b5b00
CSchemaType* g_pSchemaType_EngineLoopState = nullptr;  // 0x3b5b08

// src: guess - initializes cached schema types for host.dll (0x1f03e0, 979 B)
void InitHostSchemaTypes() {
    ISchemaTypeScopeHost* pScope = g_pSchemaSystemHost->FindTypeScopeForModule("host.dll");

    g_pSchemaType_Void = pScope->FindBuiltinType(0);
    g_pSchemaType_Float32 = pScope->FindBuiltinType(2);
    g_pSchemaType_Float64 = pScope->FindBuiltinType(3);
    g_pSchemaType_Int8 = pScope->FindBuiltinType(4);
    g_pSchemaType_Int16 = pScope->FindBuiltinType(5);
    g_pSchemaType_Int32 = pScope->FindBuiltinType(6);
    g_pSchemaType_Int64 = pScope->FindBuiltinType(7);
    g_pSchemaType_Uint8 = pScope->FindBuiltinType(8);
    g_pSchemaType_Uint16 = pScope->FindBuiltinType(9);
    g_pSchemaType_Uint32 = pScope->FindBuiltinType(10);
    g_pSchemaType_Uint64 = pScope->FindBuiltinType(11);
    g_pSchemaType_Bool = pScope->FindBuiltinType(12);
    g_pSchemaType_Char = pScope->FindBuiltinType(13);

    g_pSchemaType_Vector = pScope->FindAtomicType("Vector", 12, 4);
    g_pSchemaType_VectorAligned = pScope->FindAtomicType("VectorAligned", 16, 16);
    g_pSchemaType_Vector2D = pScope->FindAtomicType("Vector2D", 8, 4);
    g_pSchemaType_Vector4D = pScope->FindAtomicType("Vector4D", 16, 4);
    g_pSchemaType_QAngle = pScope->FindAtomicType("QAngle", 12, 4);
    g_pSchemaType_Quaternion = pScope->FindAtomicType("Quaternion", 16, 4);
    g_pSchemaType_RadianEuler = pScope->FindAtomicType("RadianEuler", 12, 4);
    g_pSchemaType_DegreeEuler = pScope->FindAtomicType("DegreeEuler", 12, 4);
    g_pSchemaType_VMatrix = pScope->FindAtomicType("VMatrix", 64, 4);
    g_pSchemaType_Matrix3x4 = pScope->FindAtomicType("matrix3x4_t", 48, 4);
    g_pSchemaType_Matrix3x4a = pScope->FindAtomicType("matrix3x4a_t", 48, 16);
    g_pSchemaType_CTransform = pScope->FindAtomicType("CTransform", 32, 16);
    g_pSchemaType_Color = pScope->FindAtomicType("Color", 4, 1);
    g_pSchemaType_CUtlSymbolLargeA = pScope->FindAtomicType("CUtlSymbolLarge", 8, 8);
    g_pSchemaType_CUtlString = pScope->FindAtomicType("CUtlString", 8, 8);
    g_pSchemaType_CUtlSymbol = pScope->FindAtomicType("CUtlSymbol", 2, 2);
    g_pSchemaType_CUtlSymbolLargeB = pScope->FindAtomicType("CUtlSymbolLarge", 8, 8);
    g_pSchemaType_CUtlStringToken = pScope->FindAtomicType("CUtlStringToken", 4, 4);
    g_pSchemaType_Fltx4 = pScope->FindAtomicType("fltx4", 16, 16);
    g_pSchemaType_CEntityIndex = pScope->FindAtomicType("CEntityIndex", 4, 4);

    g_pSchemaType_EngineLoopState = pScope->FindDeclaredClass("EngineLoopState_t");
}
