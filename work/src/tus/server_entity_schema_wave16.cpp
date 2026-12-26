// src: server.dll SchemaClassOps Wave 16 (3 canonical 14.29.30148 funcs = 1,024 B):
//      0x423f60 SchemaVirtualClassOpsWithFieldTypes<CAmbientGeneric> (356 B)
//      0x8a2360 SchemaVirtualClassOpsWithFieldTypes<CPhysMotor> (340 B)
//      0x430f20 SchemaVirtualClassOpsWithFieldTypes<CBaseToggle> (328 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

struct CUtlSymbolLargeInit16 {
    const char* m_pString;
    CUtlSymbolLargeInit16() : m_pString(nullptr) {}
};

struct CHandleInit16 {
    int32_t m_Index;
    CHandleInit16() : m_Index(-1) {}
};

class CBaseEntity16 {
public:
    CBaseEntity16(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity16() {}                               // slot 1

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity16) == 0x440, "CBaseEntity16 size");

class CBaseModelEntity16 : public CBaseEntity16 {
public:
    CBaseModelEntity16(); // src: server.dll:0x703570
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntity16) == 0x638, "CBaseModelEntity16 size");

// ============================================================================
// 1. server.dll:0x423f60 (356 B) — CAmbientGeneric
// ============================================================================
class CAmbientGeneric : public CBaseEntity16 {
public:
    uint64_t m_aSoundState[(0x4b8 - 0x440) / 8]; // +0x440..+0x4b7
    CUtlSymbolLargeInit16 m_iszSound;            // +0x4b8
    CUtlSymbolLargeInit16 m_iszSourceName;       // +0x4c0
    CHandleInit16 m_hSoundSource;                // +0x4c8
    CHandleInit16 m_hSoundEnt;                   // +0x4cc
    int32_t m_nSoundFlags;                       // +0x4d0
    CHandleInit16 m_hExtraTarget;                // +0x4d4

    CAmbientGeneric()
        : m_nSoundFlags(0)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        SchemaClassFieldStorage<CAmbientGeneric>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("dynpitchvol_t");
    }
};
static_assert(sizeof(CAmbientGeneric) == 0x4d8, "CAmbientGeneric size");

// ============================================================================
// 3. server.dll:0x8a2360 (340 B) — CPhysMotor
// ============================================================================
class CMotorController {
public:
    virtual void MotorSlot0() {}
    uint64_t m_aMotorData[3];
};
static_assert(sizeof(CMotorController) == 0x20, "CMotorController size");

class CPhysMotor : public CBaseEntity16 {
public:
    CUtlSymbolLargeInit16 m_iszAttachedName; // +0x440
    CHandleInit16 m_hAttachedObject;         // +0x448
    uint32_t m_nMotorPad;                    // +0x44c
    uint64_t m_aMotorMid[4];                 // +0x450..+0x46f
    CMotorController m_motor;                // +0x470..+0x48f

    CPhysMotor() {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        SchemaClassFieldStorage<CPhysMotor>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("CMotorController");
    }
};
static_assert(sizeof(CPhysMotor) == 0x490, "CPhysMotor size");

// ============================================================================
// 4. server.dll:0x430f20 (328 B) — CBaseToggle
// ============================================================================
class CBaseToggle : public CBaseModelEntity16 {
public:
    uint64_t m_aTogglePre[2];     // +0x638..+0x647
    bool m_bToggleFlag;           // +0x648
    uint8_t m_aToggleMid[0x43];   // +0x649..+0x68b
    int32_t m_hActivator;         // +0x68c
    uint64_t m_aToggleMid2[4];    // +0x690..+0x6af
    const char* m_iszMaster;      // +0x6b0

    CBaseToggle()
        : m_bToggleFlag(false)
    {
        m_hActivator = -1;
        m_iszMaster = nullptr;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        SchemaClassFieldStorage<CBaseToggle>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("TOGGLE_STATE");
    }
};
static_assert(sizeof(CBaseToggle) == 0x6b8, "CBaseToggle size");

template void* SchemaVirtualClassOpsWithFieldTypes<CAmbientGeneric>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPhysMotor>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CBaseToggle>(int, void*, const void*);
