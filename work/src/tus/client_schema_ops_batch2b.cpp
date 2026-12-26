// src: RTTI (.?AVC_FlexCycler@@, .?AVC_ServerRagdollAttached@@, .?AVC_LocalTempEntity@@ in client.dll);
//      schema class bindings in client.dll .data.
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, Schema_DynamicBinding)
// for 3 open client.dll BaseAnimating entity classes (flat MI hierarchy, IParticlePropertyOuter tail to +0x898):
//   0x30e870 (230 B) C_FlexCycler
//   0x893cb0 (263 B) C_ServerRagdollAttached
//   0x311ad0 (288 B) C_LocalTempEntity

#include <stddef.h>
#include <stdint.h>
#include "source2/schemasystem/schema_class_binding.h"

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
    uint8_t m_EntityToAnimTail[0x850]; // +0x048..+0x898 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity..C_BaseAnimating tail
};
static_assert(sizeof(IParticlePropertyOuter) == 0x858, "IParticlePropertyOuter size");

class IBoneTransformOverride {
public:
    virtual void BoneTransformStub();
};
static_assert(sizeof(IBoneTransformOverride) == 0x08, "IBoneTransformOverride size");

class C_SpriteRenderer {
public:
    virtual void SpriteRendererStub();
};
static_assert(sizeof(C_SpriteRenderer) == 0x08, "C_SpriteRenderer size");

class C_BaseFlex : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter, public IBoneTransformOverride {
public:
    C_BaseFlex(); // src: client.dll:0x7d2e40
    uint8_t m_OverlayData[0x1b8]; // +0x8a0..+0xa58 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimatingOverlay fields
};
static_assert(sizeof(C_BaseFlex) == 0xa58, "C_BaseFlex size");

class C_ServerRagdoll : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter, public IBoneTransformOverride {
public:
    C_ServerRagdoll(); // src: client.dll:0x892230
    uint8_t m_RagdollData[0x70]; // +0x8a0..+0x910 // RULE-EXCEPTION: filler-member, opaque C_ServerRagdoll fields
};
static_assert(sizeof(C_ServerRagdoll) == 0x910, "C_ServerRagdoll size");

class C_BaseAnimating : public CEntityInstance {
public:
    C_BaseAnimating(); // src: client.dll:0x5e5320
};
static_assert(sizeof(C_BaseAnimating) == 0x38, "C_BaseAnimating size");

// ---- 1. C_FlexCycler (0x30e870, 230 B, sizeof 0x2a98) ----
class C_FlexCycler : public C_BaseFlex {
public:
    C_FlexCycler() {
        m_iszSentence = nullptr;
        m_sentence = 0;
        m_hCurrLayerSequence = 0;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    uint8_t m_FlexData[0x2028];   // +0x0a58..+0x2a80 // RULE-EXCEPTION: filler-member, opaque C_FlexCycler flex targets
    int32_t m_hCurrLayerSequence; // +0x2a80
    uint32_t m_Align2A84;         // +0x2a84
    const char* m_iszSentence;    // +0x2a88
    int32_t m_sentence;           // +0x2a90
    uint32_t m_Align2A94;         // +0x2a94
};
static_assert(offsetof(C_FlexCycler, m_hCurrLayerSequence) == 0x2a80, "C_FlexCycler::m_hCurrLayerSequence");
static_assert(offsetof(C_FlexCycler, m_iszSentence) == 0x2a88, "C_FlexCycler::m_iszSentence");
static_assert(offsetof(C_FlexCycler, m_sentence) == 0x2a90, "C_FlexCycler::m_sentence");
static_assert(sizeof(C_FlexCycler) == 0x2a98, "C_FlexCycler size");

// ---- 2. C_ServerRagdollAttached (0x893cb0, 263 B, sizeof 0x948) ----
class C_ServerRagdollAttached : public C_ServerRagdoll {
public:
    C_ServerRagdollAttached() {
        m_boneIndexAttached = 0;
        m_ragdollAttachedObjectIndex = 0;
        m_attachmentPointBoneSpace.y = 0.0f;
        m_attachmentPointBoneSpace.z = 0.0f;
        m_attachmentPointBoneSpace.x = 0.0f;
        m_attachmentPointRagdollSpace.y = 0.0f;
        m_attachmentPointRagdollSpace.z = 0.0f;
        m_attachmentPointRagdollSpace.x = 0.0f;
        m_bHasParent = false;
        m_vecOffset.x = 0.0f;
        m_vecOffset.y = 0.0f;
        m_vecOffset.z = 0.0f;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    int32_t m_boneIndexAttached;                   // +0x910
    int32_t m_ragdollAttachedObjectIndex;          // +0x914
    struct Vec3Raw { float x, y, z; };
    Vec3Raw m_attachmentPointBoneSpace;            // +0x918
    Vec3Raw m_attachmentPointRagdollSpace;         // +0x924
    Vec3Raw m_vecOffset;                           // +0x930
    float m_parentTime;                            // +0x93c
    bool m_bHasParent;                             // +0x940
    uint8_t m_Align941[7];                         // +0x941..+0x948
};
static_assert(offsetof(C_ServerRagdollAttached, m_vecOffset) == 0x930, "C_ServerRagdollAttached::m_vecOffset");
static_assert(offsetof(C_ServerRagdollAttached, m_bHasParent) == 0x940, "C_ServerRagdollAttached::m_bHasParent");
static_assert(sizeof(C_ServerRagdollAttached) == 0x948, "C_ServerRagdollAttached size");

// ---- 3. C_LocalTempEntity (0x311ad0, 288 B, sizeof 0x958) ----
class C_LocalTempEntity : public C_BaseAnimating, public IPredictionCopyable, public IParticlePropertyOuter, public C_SpriteRenderer {
public:
    C_LocalTempEntity() {
        m_tentOffset.x = 0.0f; m_tentOffset.y = 0.0f; m_tentOffset.z = 0.0f;
        m_vecTempEntVelocity.x = 0.0f; m_vecTempEntVelocity.y = 0.0f; m_vecTempEntVelocity.z = 0.0f;
        m_vecTempEntAngVelocity.x = 0.0f; m_vecTempEntAngVelocity.y = 0.0f; m_vecTempEntAngVelocity.z = 0.0f;
        m_vecNormal.x = 0.0f; m_vecNormal.y = 0.0f; m_vecNormal.z = 0.0f;
        m_vecTempEntAcceleration.x = 0.0f; m_vecTempEntAcceleration.y = 0.0f; m_vecTempEntAcceleration.z = 0.0f;
        m_pszImpactEffect = nullptr;
        m_flags = 0;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    struct Vec3Raw { float x, y, z; };
    uint8_t m_TempHead[0x10];            // +0x8a0..+0x8b0 // RULE-EXCEPTION: filler-member, opaque C_LocalTempEntity prefix
    int32_t m_flags;                     // +0x8b0
    float m_die;                         // +0x8b4
    float m_flFrameMax;                  // +0x8b8
    float m_x;                           // +0x8bc
    float m_y;                           // +0x8c0
    float m_fadeSpeed;                   // +0x8c4
    float m_bounceFactor;                // +0x8c8
    int32_t m_hitSound;                  // +0x8cc
    int32_t m_priority;                  // +0x8d0
    Vec3Raw m_tentOffset;                // +0x8d4
    Vec3Raw m_vecTempEntAngVelocity;     // +0x8e0
    uint8_t m_tempent_renderamt;         // +0x8ec
    uint8_t m_Align8ED[3];               // +0x8ed..+0x8f0
    Vec3Raw m_vecNormal;                 // +0x8f0
    float m_flSpriteScale;               // +0x8fc
    int32_t m_nFlickerFrame;             // +0x900
    float m_flFrameRate;                 // +0x904
    float m_flFrame;                     // +0x908
    uint32_t m_Align90C;                 // +0x90c
    const char* m_pszImpactEffect;       // +0x910
    const char* m_pszParticleEffect;     // +0x918
    bool m_bParticleCollision;           // +0x920
    uint8_t m_Align921[3];               // +0x921..+0x924
    int32_t m_iLastCollisionFrame;       // +0x924
    float m_vLastCollisionOrigin[3];     // +0x928
    Vec3Raw m_vecTempEntVelocity;        // +0x934
    float m_vecPrevAbsOrigin[3];         // +0x940
    Vec3Raw m_vecTempEntAcceleration;    // +0x94c
};
static_assert(offsetof(C_LocalTempEntity, m_flags) == 0x8b0, "C_LocalTempEntity::m_flags");
static_assert(offsetof(C_LocalTempEntity, m_tentOffset) == 0x8d4, "C_LocalTempEntity::m_tentOffset");
static_assert(offsetof(C_LocalTempEntity, m_pszImpactEffect) == 0x910, "C_LocalTempEntity::m_pszImpactEffect");
static_assert(sizeof(C_LocalTempEntity) == 0x958, "C_LocalTempEntity size");

// ---- Explicit template instantiations ----
template void* SchemaVirtualClassOps<C_FlexCycler>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_ServerRagdollAttached>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_LocalTempEntity>(int, void*, const void*);
