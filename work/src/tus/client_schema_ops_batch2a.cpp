// src: RTTI (.?AVC_DynamicPropClientside@@, .?AVC_DACBoardBuddy@@, .?AVC_PhysPropClientside@@ in client.dll);
//      schema class bindings in client.dll .data.
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, Schema_DynamicBinding)
// for 3 open client.dll BreakableProp entity classes (flat MI hierarchy, IParticlePropertyOuter tail to +0x8d8):
//   0x307580 (217 B) C_DynamicPropClientside
//   0x619eb0 (264 B) C_DACBoardBuddy
//   0x310470 (265 B) C_PhysPropClientside

#include <stddef.h>
#include <stdint.h>
#include "source2/schemasystem/schema_class_binding.h"

// src: RTTI .?AVIMemAlloc@@ / g_pMemAlloc (tier0_memalloc.h already defines operator new/delete).
class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    void Set(const char* pValue); // src: client.dll:0xbf7c40 ?Set@CUtlString@@QEAAXPEBD@Z
private:
    const char* m_pString;
};
static_assert(sizeof(CUtlString) == 8, "CUtlString size");

// ---- Flat MI base interfaces (exact RTTI base names and subobject offsets) ----
class IHandleEntity {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding() = 0; // slot 0 (+0x00)
    virtual ~IHandleEntity();                                 // slot 1 (+0x08)
};

class CEntityInstance : public IHandleEntity {
public:
    uint8_t m_InstanceData[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque CEntityInstance prefix
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size");

class IPredictionCopyable {
public:
    virtual void PredictionCopyStub(); // slot 0
};
static_assert(sizeof(IPredictionCopyable) == 0x08, "IPredictionCopyable size");

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyStub(); // slot 0
    uint8_t m_BaseEntityHead[0x25c];   // +0x048..+0x2a4 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
    uint32_t m_spawnflags;             // +0x2a4
    uint8_t m_EntityToPropTail[0x630]; // +0x2a8..+0x8d8 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity..CBaseProp tail
};
static_assert(sizeof(IParticlePropertyOuter) == 0x898, "IParticlePropertyOuter size");

class IBreakableWithPropData {
public:
    virtual void BreakableStub();
};
static_assert(sizeof(IBreakableWithPropData) == 0x08, "IBreakableWithPropData size");

class C_DynamicProp : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter, public IBreakableWithPropData {
public:
    C_DynamicProp(); // src: client.dll:0x6e3a30
    uint8_t m_DynamicPropData[0x238]; // +0x8e0..+0xb18 // RULE-EXCEPTION: filler-member, opaque C_BreakableProp/C_DynamicProp fields
};
static_assert(offsetof(C_DynamicProp, m_spawnflags) == 0x2a4, "C_DynamicProp::m_spawnflags");
static_assert(sizeof(C_DynamicProp) == 0xb18, "C_DynamicProp size");

class C_BreakableProp : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter, public IBreakableWithPropData {
public:
    C_BreakableProp(); // src: client.dll:0x604ce0
    uint8_t m_BreakableData[0x108]; // +0x8e0..+0x9e8 // RULE-EXCEPTION: filler-member, opaque C_BreakableProp fields
};
static_assert(offsetof(C_BreakableProp, m_spawnflags) == 0x2a4, "C_BreakableProp::m_spawnflags");
static_assert(sizeof(C_BreakableProp) == 0x9e8, "C_BreakableProp size");

// ---- 1. C_DynamicPropClientside (0x307580, 217 B, sizeof 0xb20) ----
class C_DynamicPropClientside : public C_DynamicProp {
public:
    C_DynamicPropClientside() : m_bNoInterpolate(false) {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
    bool m_bNoInterpolate; // +0xb18
    uint8_t m_AlignB19[7]; // +0xb19..+0xb20
};
static_assert(offsetof(C_DynamicPropClientside, m_bNoInterpolate) == 0xb18, "C_DynamicPropClientside::m_bNoInterpolate");
static_assert(sizeof(C_DynamicPropClientside) == 0xb20, "C_DynamicPropClientside size");

// ---- 2. C_DACBoardBuddy (0x619eb0, 264 B, sizeof 0xb48) ----
class C_DACBoardBuddy : public C_DynamicProp {
public:
    C_DACBoardBuddy()
        : m_nStateA(0), m_nStateB(0), m_hHandleA(-1), m_hHandleB(-1), m_flLastUpdateTime(0.0f) {
        m_szModelName.Set("");
        m_bUpdateModel = true;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    int32_t m_nStateA;        // +0xb18
    int32_t m_nStateB;        // +0xb1c
    int32_t m_hHandleA;       // +0xb20
    int32_t m_hHandleB;       // +0xb24
    float m_vDesiredPos[3];   // +0xb28
    float m_flLastUpdateTime; // +0xb34
    CUtlString m_szModelName; // +0xb38
    bool m_bUpdateModel;      // +0xb40
    uint8_t m_AlignB41[7];    // +0xb41..+0xb48
};
static_assert(offsetof(C_DACBoardBuddy, m_szModelName) == 0xb38, "C_DACBoardBuddy::m_szModelName");
static_assert(offsetof(C_DACBoardBuddy, m_bUpdateModel) == 0xb40, "C_DACBoardBuddy::m_bUpdateModel");
static_assert(sizeof(C_DACBoardBuddy) == 0xb48, "C_DACBoardBuddy size");

// ---- 3. C_PhysPropClientside (0x310470, 265 B, sizeof 0xa28) ----
class C_PhysPropClientside : public C_BreakableProp {
public:
    C_PhysPropClientside() {
        m_iszPhysicsDamageTableName = nullptr;
        m_iszBasePropData = nullptr;
        m_fDeathTime = -1.0f;
        m_impactEnergyScale = 1.0f;
        if (m_spawnflags != 0) {
            m_spawnflags = 0;
        }
        m_flTouchDelta = 0.0f;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    float m_flTouchDelta;                    // +0x9e8
    float m_fDeathTime;                      // +0x9ec
    float m_impactEnergyScale;               // +0x9f0
    int32_t m_propSpawnFlags;                // +0x9f4
    float m_inertiaScale;                    // +0x9f8
    float m_flDmgModBullet;                  // +0x9fc
    float m_flDmgModClub;                    // +0xa00
    float m_flDmgModExplosive;               // +0xa04
    float m_flDmgModFire;                    // +0xa08
    uint32_t m_AlignA0C;                     // +0xa0c
    const char* m_iszPhysicsDamageTableName; // +0xa10
    const char* m_iszBasePropData;           // +0xa18
    int32_t m_iInteractions;                 // +0xa20
    bool m_bHasBreakPiecesOrCommands;        // +0xa24
    uint8_t m_AlignA25[3];                   // +0xa25..+0xa28
};
static_assert(sizeof(C_PhysPropClientside) == 0xa28, "C_PhysPropClientside size");

// ---- Explicit template instantiations ----
template void* SchemaVirtualClassOps<C_DynamicPropClientside>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DACBoardBuddy>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_PhysPropClientside>(int, void*, const void*);
