// src: RTTI (.?AVC_DynamicPropClientside@@, .?AVC_DOTA_LightInfo@@, .?AVCPointOffScreenIndicatorUi@@,
//      .?AVC_FlexCycler@@, .?AVC_EconWearable@@, .?AVC_TFWearableItem@@, .?AVC_EnvWindClientside@@,
//      .?AVC_EnvWind@@, .?AVC_DAC_ChallengeMapClaim@@, .?AVC_EnvProjectedTexture@@,
//      .?AVC_DAC_ChallengeMapChallenge@@, .?AVCInfoWorldLayer@@, .?AVC_ServerRagdollAttached@@,
//      .?AVC_DACBoardBuddy@@, .?AVC_PhysPropClientside@@, .?AVC_EnvScreenEffect@@,
//      .?AVC_LocalTempEntity@@, .?AVC_DAC_Wearable@@, .?AVC_GenericFlexCycler@@,
//      .?AVC_GenericFlexCyclerAlias_cycler@@ in client.dll); schema class bindings in client.dll .data.
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, Schema_DynamicBinding)
// for 20 open client.dll entity classes:
//   0x307580 (217 B) C_DynamicPropClientside
//   0x991910 (220 B) C_DOTA_LightInfo
//   0x0812d0 (230 B) CPointOffScreenIndicatorUi
//   0x30e870 (230 B) C_FlexCycler
//   0x9365c0 (234 B) C_EconWearable
//   0x9366b0 (234 B) C_TFWearableItem
//   0x303e50 (236 B) C_EnvWindClientside
//   0x8c11a0 (236 B) C_EnvWind
//   0x61bdf0 (242 B) C_DAC_ChallengeMapClaim
//   0x304b70 (250 B) C_EnvProjectedTexture
//   0x61b8d0 (257 B) C_DAC_ChallengeMapChallenge
//   0x28d620 (263 B) CInfoWorldLayer
//   0x893cb0 (263 B) C_ServerRagdollAttached
//   0x619eb0 (264 B) C_DACBoardBuddy
//   0x310470 (265 B) C_PhysPropClientside
//   0x7f6830 (277 B) C_EnvScreenEffect
//   0x311ad0 (288 B) C_LocalTempEntity
//   0x6327f0 (293 B) C_DAC_Wearable
//   0x30e960 (302 B) C_GenericFlexCycler
//   0x84e1f0 (302 B) C_GenericFlexCyclerAlias_cycler

#include <stddef.h>
#include <stdint.h>
#include "source2/schemasystem/schema_class_binding.h"

namespace {

struct SchemaVector3_t {
    float x;
    float y;
    float z;
    SchemaVector3_t() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SchemaVector3ZYX_t {
    float x;
    float y;
    float z;
    SchemaVector3ZYX_t() {
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
    }
};

struct SchemaHandleInit_t {
    uint32_t m_Index;
    SchemaHandleInit_t() : m_Index(0xffffffffu) {}
};

struct SchemaPtrZero_t {
    const char* m_pValue;
    SchemaPtrZero_t() : m_pValue(nullptr) {}
};

struct SchemaBoolPairZero_t {
    bool m_bA;
    bool m_bB;
    SchemaBoolPairZero_t() : m_bA(false), m_bB(false) {}
};

struct SchemaIntZero_t {
    int32_t m_Value;
    SchemaIntZero_t() : m_Value(0) {}
};

struct SchemaIntNegOne_t {
    int32_t m_Value;
    SchemaIntNegOne_t() : m_Value(-1) {}
};

template <typename T>
struct SchemaNetVar_t {
    T m_Value;
    SchemaNetVar_t() : m_Value() {}
    void Set(T v) {
        if (m_Value != v) {
            m_Value = v;
        }
    }
};

} // namespace

// src: RTTI .?AVIMemAlloc@@ / g_pMemAlloc (tier0_memalloc.h already defines operator new/delete).
class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    void Set(const char* pValue); // src: client.dll:0xbf7c40 ?Set@CUtlString@@QEAAXPEBD@Z
private:
    const char* m_pString;
};
static_assert(sizeof(CUtlString) == 8, "CUtlString size");

// ---- Core entity base hierarchy (exact RTTI base names and subobject offsets) ----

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
};
static_assert(sizeof(IParticlePropertyOuter) == 0x08, "IParticlePropertyOuter size");

class C_BaseEntity : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    C_BaseEntity(); // src: client.dll:0x7c41e0

    uint8_t m_BaseEntityHead[0x25c]; // +0x048..+0x2a4 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
    uint32_t m_spawnflags;           // +0x2a4
    uint8_t m_BaseEntityTail[0x230]; // +0x2a8..+0x4d8 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity tail
};
static_assert(offsetof(C_BaseEntity, m_spawnflags) == 0x2a4, "C_BaseEntity::m_spawnflags");
static_assert(sizeof(C_BaseEntity) == 0x4d8, "C_BaseEntity size");

class C_PointEntity : public C_BaseEntity {
public:
    C_PointEntity() {}
};
static_assert(sizeof(C_PointEntity) == 0x4d8, "C_PointEntity size");

class C_BaseModelEntity : public C_BaseEntity {
public:
    uint8_t m_ModelEntityData[0x210]; // +0x4d8..+0x6e8 // RULE-EXCEPTION: filler-member, opaque C_BaseModelEntity fields
};
static_assert(sizeof(C_BaseModelEntity) == 0x6e8, "C_BaseModelEntity size");

class C_ModelPointEntity : public C_BaseModelEntity {
public:
    C_ModelPointEntity(); // src: client.dll:0x5fe360
};
static_assert(sizeof(C_ModelPointEntity) == 0x6e8, "C_ModelPointEntity size");

class C_BaseAnimating : public C_BaseModelEntity {
public:
    C_BaseAnimating(); // src: client.dll:0x5e5320
    uint8_t m_BaseAnimatingData[0x1b0]; // +0x6e8..+0x898 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimating fields
};
static_assert(sizeof(C_BaseAnimating) == 0x898, "C_BaseAnimating size");

class IBoneTransformOverride {
public:
    virtual void BoneTransformStub();
};
static_assert(sizeof(IBoneTransformOverride) == 0x08, "IBoneTransformOverride size");

class C_BaseAnimatingOverlay : public C_BaseAnimating, public IBoneTransformOverride {
public:
    uint8_t m_OverlayData[0x1b8]; // +0x8a0..+0xa58 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimatingOverlay fields
};
static_assert(sizeof(C_BaseAnimatingOverlay) == 0xa58, "C_BaseAnimatingOverlay size");

class C_BaseFlex : public C_BaseAnimatingOverlay {
public:
    C_BaseFlex(); // src: client.dll:0x7d2e40
};
static_assert(sizeof(C_BaseFlex) == 0xa58, "C_BaseFlex size");

class CBaseProp : public C_BaseAnimating {
public:
    uint8_t m_BasePropData[0x40]; // +0x898..+0x8d8 // RULE-EXCEPTION: filler-member, opaque CBaseProp fields
};
static_assert(sizeof(CBaseProp) == 0x8d8, "CBaseProp size");

class IBreakableWithPropData {
public:
    virtual void BreakableStub();
};
static_assert(sizeof(IBreakableWithPropData) == 0x08, "IBreakableWithPropData size");

class C_BreakableProp : public CBaseProp, public IBreakableWithPropData {
public:
    C_BreakableProp(); // src: client.dll:0x604ce0
    uint8_t m_BreakableData[0x108]; // +0x8e0..+0x9e8 // RULE-EXCEPTION: filler-member, opaque C_BreakableProp fields
};
static_assert(sizeof(C_BreakableProp) == 0x9e8, "C_BreakableProp size");

class C_DynamicProp : public C_BreakableProp {
public:
    C_DynamicProp(); // src: client.dll:0x6e3a30
    uint8_t m_DynamicPropData[0x130]; // +0x9e8..+0xb18 // RULE-EXCEPTION: filler-member, opaque C_DynamicProp fields
};
static_assert(sizeof(C_DynamicProp) == 0xb18, "C_DynamicProp size");

class IHasAttributes {
public:
    virtual void HasAttributesStub();
};
static_assert(sizeof(IHasAttributes) == 0x08, "IHasAttributes size");

class C_EconEntity : public C_BaseFlex, public IHasAttributes {
public:
    C_EconEntity(); // src: client.dll:0x8e0400
    uint8_t m_EconEntityData[0x190]; // +0xa60..+0xbf0 // RULE-EXCEPTION: filler-member, opaque C_EconEntity fields
};
static_assert(sizeof(C_EconEntity) == 0xbf0, "C_EconEntity size");

class IClientUIDialogListener {
public:
    virtual void DialogListenerStub();
};
static_assert(sizeof(IClientUIDialogListener) == 0x08, "IClientUIDialogListener size");

class C_PointClientUIWorldPanel : public C_BaseModelEntity, public IClientUIDialogListener {
public:
    C_PointClientUIWorldPanel(); // src: client.dll:0x07e820
    uint8_t m_WorldPanelData[0x238]; // +0x6f0..+0x928 // RULE-EXCEPTION: filler-member, opaque C_PointClientUIWorldPanel fields
};
static_assert(sizeof(C_PointClientUIWorldPanel) == 0x928, "C_PointClientUIWorldPanel size");

class C_ServerRagdoll : public C_BaseAnimating, public IBoneTransformOverride {
public:
    C_ServerRagdoll(); // src: client.dll:0x892230
    uint8_t m_RagdollData[0x70]; // +0x8a0..+0x910 // RULE-EXCEPTION: filler-member, opaque C_ServerRagdoll fields
};
static_assert(sizeof(C_ServerRagdoll) == 0x910, "C_ServerRagdoll size");

class CEntityIOOutput {
public:
    virtual void OutputStub0();
    virtual void OutputStub1();
    CEntityIOOutput() {
        m_nFlags = 0;
        m_pValue = nullptr;
    }
    uint64_t m_pConnection; // +0x08
    uint64_t m_pDesc;       // +0x10
    void* m_pValue;         // +0x18
    int32_t m_nFlags;       // +0x20
    uint32_t m_nAlign24;    // +0x24
};
static_assert(sizeof(CEntityIOOutput) == 0x28, "CEntityIOOutput size");

class CLightInfoBase {
public:
    CLightInfoBase(void* pOwner = nullptr); // src: client.dll:0x982720
    virtual void LightInfoStub();
    uint8_t m_LightData[0x3f0]; // +0x008..+0x3f8 // RULE-EXCEPTION: filler-member, opaque CLightInfoBase fields
};
static_assert(sizeof(CLightInfoBase) == 0x3f8, "CLightInfoBase size");

class CProjectedTextureBase {
public:
    CProjectedTextureBase(); // src: client.dll:0x7f4880
    virtual void ProjectedTextureStub();
    uint8_t m_ProjData[0x1e8]; // +0x008..+0x1f0 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase fields
};
static_assert(sizeof(CProjectedTextureBase) == 0x1f0, "CProjectedTextureBase size");

class C_CEnvWindShared {
public:
    C_CEnvWindShared(); // src: client.dll:0x847200
    virtual void WindSharedStub();
    uint8_t m_WindData[0x238]; // +0x008..+0x240 // RULE-EXCEPTION: filler-member, opaque C_CEnvWindShared fields
};
static_assert(sizeof(C_CEnvWindShared) == 0x240, "C_CEnvWindShared size");

class C_SpriteRenderer {
public:
    virtual void SpriteRendererStub();
};
static_assert(sizeof(C_SpriteRenderer) == 0x08, "C_SpriteRenderer size");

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

// ---- 2. C_DOTA_LightInfo (0x991910, 220 B, sizeof 0x8d0) ----
class C_DOTA_LightInfo : public C_BaseEntity, public CLightInfoBase {
public:
    C_DOTA_LightInfo() : CLightInfoBase(nullptr) {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
};
static_assert(sizeof(C_DOTA_LightInfo) == 0x8d0, "C_DOTA_LightInfo size");

// ---- 3. CPointOffScreenIndicatorUi (0x0812d0, 230 B, sizeof 0x938) ----
class CPointOffScreenIndicatorUi : public C_PointClientUIWorldPanel {
public:
    CPointOffScreenIndicatorUi() {
        m_pTargetPanel = nullptr;
        m_bBeenEnabled = false;
        m_bHide = false;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    bool m_bBeenEnabled;      // +0x928
    bool m_bHide;             // +0x929
    uint16_t m_Align92A;      // +0x92a
    float m_flSeenTargetTime; // +0x92c
    void* m_pTargetPanel;     // +0x930
};
static_assert(offsetof(CPointOffScreenIndicatorUi, m_bBeenEnabled) == 0x928, "CPointOffScreenIndicatorUi::m_bBeenEnabled");
static_assert(offsetof(CPointOffScreenIndicatorUi, m_pTargetPanel) == 0x930, "CPointOffScreenIndicatorUi::m_pTargetPanel");
static_assert(sizeof(CPointOffScreenIndicatorUi) == 0x938, "CPointOffScreenIndicatorUi size");

// ---- 4. C_FlexCycler (0x30e870, 230 B, sizeof 0x2a98) ----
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

// ---- 5. C_EconWearable (0x9365c0, 234 B, sizeof 0xbf8) ----
class C_EconWearable : public C_EconEntity {
public:
    C_EconWearable() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
    SchemaIntZero_t m_nWearableState; // +0xbf0
    uint32_t m_AlignBF4;              // +0xbf4
};
static_assert(sizeof(C_EconWearable) == 0xbf8, "C_EconWearable size");

// ---- 6. C_TFWearableItem (0x9366b0, 234 B, sizeof 0xbf8) ----
class C_TFWearableItem : public C_EconWearable {
public:
    C_TFWearableItem() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
};
static_assert(sizeof(C_TFWearableItem) == 0xbf8, "C_TFWearableItem size");

// ---- 7. C_EnvWindClientside (0x303e50, 236 B, sizeof 0x718) ----
class C_EnvWindClientside : public C_BaseEntity {
public:
    class NetworkVar_m_EnvWindShared : public C_CEnvWindShared {};
    C_EnvWindClientside() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
    NetworkVar_m_EnvWindShared m_EnvWindShared; // +0x4d8
};
static_assert(offsetof(C_EnvWindClientside, m_EnvWindShared) == 0x4d8, "C_EnvWindClientside::m_EnvWindShared");
static_assert(sizeof(C_EnvWindClientside) == 0x718, "C_EnvWindClientside size");

// ---- 8. C_EnvWind (0x8c11a0, 236 B, sizeof 0x718) ----
class C_EnvWind : public C_BaseEntity {
public:
    class NetworkVar_m_EnvWindShared : public C_CEnvWindShared {};
    C_EnvWind() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
    NetworkVar_m_EnvWindShared m_EnvWindShared; // +0x4d8
};
static_assert(offsetof(C_EnvWind, m_EnvWindShared) == 0x4d8, "C_EnvWind::m_EnvWindShared");
static_assert(sizeof(C_EnvWind) == 0x718, "C_EnvWind size");

// ---- 9. C_DAC_ChallengeMapClaim (0x61bdf0, 242 B, sizeof 0xb30) ----
class C_DAC_ChallengeMapClaim : public C_DynamicProp {
public:
    C_DAC_ChallengeMapClaim() {
        m_iszClaimName = nullptr;
        m_bClaimStateA = false;
        m_bClaimStateB = false;
        m_nClaimIndex = -1;
        m_bClaimStateC = false;
        m_bClaimStateD = false;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    const char* m_iszClaimName; // +0xb18
    bool m_bClaimStateA;        // +0xb20
    bool m_bClaimStateB;        // +0xb21
    uint16_t m_AlignB22;        // +0xb22
    int32_t m_nClaimIndex;      // +0xb24
    bool m_bClaimStateC;        // +0xb28
    bool m_bClaimStateD;        // +0xb29
    uint8_t m_AlignB2A[6];      // +0xb2a..+0xb30
};
static_assert(sizeof(C_DAC_ChallengeMapClaim) == 0xb30, "C_DAC_ChallengeMapClaim size");

// ---- 10. C_EnvProjectedTexture (0x304b70, 250 B, sizeof 0x8d8) ----
class C_EnvProjectedTexture : public C_ModelPointEntity, public CProjectedTextureBase {
public:
    C_EnvProjectedTexture() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
};
static_assert(sizeof(C_EnvProjectedTexture) == 0x8d8, "C_EnvProjectedTexture size");

// ---- 11. C_DAC_ChallengeMapChallenge (0x61b8d0, 257 B, sizeof 0xb60) ----
class C_DAC_ChallengeMapChallenge : public C_DynamicProp {
public:
    C_DAC_ChallengeMapChallenge() {
        m_nIndex0 = 0;
        m_nIndex1 = 0;
        m_Handle0 = -1;
        m_Handle1 = -1;
        m_Handle2 = -1;
        m_Handle3 = -1;
        m_Handle4 = -1;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    SchemaBoolPairZero_t m_bFlagsAB; // +0xb18
    uint16_t m_AlignB1A;             // +0xb1a
    int32_t m_nIndex0;               // +0xb1c
    int32_t m_nIndex1;               // +0xb20
    uint8_t m_AlignB24[8];           // +0xb24..+0xb2c
    int32_t m_Handle0;               // +0xb2c
    int32_t m_Handle1;               // +0xb30
    int32_t m_Handle2;               // +0xb34
    int32_t m_Handle3;               // +0xb38
    int32_t m_Handle4;               // +0xb3c
    bool m_bPrestige;                // +0xb40
    uint8_t m_AlignB41[31];          // +0xb41..+0xb60
};
static_assert(sizeof(C_DAC_ChallengeMapChallenge) == 0xb60, "C_DAC_ChallengeMapChallenge size");

// ---- 12. CInfoWorldLayer (0x28d620, 263 B, sizeof 0x520) ----
class CInfoWorldLayer : public C_BaseEntity {
public:
    CInfoWorldLayer() {
        m_worldName = nullptr;
        m_layerName = nullptr;
        m_bWorldLayerVisible = false;
        m_bEntitiesSpawned = false;
        m_bCreateAsChildSpawnGroup = false;
        m_hLayerSpawnGroup = 0;
        m_bWorldLayerActuallyVisible = false;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    CEntityIOOutput m_pOutputOnEntitiesSpawned; // +0x4d8
    const char* m_worldName;                    // +0x500
    const char* m_layerName;                    // +0x508
    bool m_bWorldLayerVisible;                  // +0x510
    bool m_bEntitiesSpawned;                    // +0x511
    bool m_bCreateAsChildSpawnGroup;            // +0x512
    uint8_t m_Align513;                         // +0x513
    uint32_t m_hLayerSpawnGroup;                // +0x514
    bool m_bWorldLayerActuallyVisible;          // +0x518
    uint8_t m_Align519[7];                      // +0x519..+0x520
};
static_assert(sizeof(CInfoWorldLayer) == 0x520, "CInfoWorldLayer size");

// ---- 13. C_ServerRagdollAttached (0x893cb0, 263 B, sizeof 0x948) ----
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

// ---- 14. C_DACBoardBuddy (0x619eb0, 264 B, sizeof 0xb48) ----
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

// ---- 15. C_PhysPropClientside (0x310470, 265 B, sizeof 0xa28) ----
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

// ---- 16. C_EnvScreenEffect (0x7f6830, 277 B, sizeof 0x4e0) ----
struct ScreenEffectDelegate_t {
    void* m_pObj;
    void (*m_pfnCallback)();
};
class IScreenEffectManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void RegisterEffect(int32_t nSlot, const ScreenEffectDelegate_t* pDel, void* pCtx, int32_t nOrder = 0); // slot 12 (+0x60)
};
extern IScreenEffectManager* g_pScreenEffectMgr; // src: client.dll:0x118f6e0
extern void* g_pScreenEffectCtx;                 // src: client.dll:0x118d868
extern void* ScreenEffect_GetDelegateTarget(C_BaseEntity* pEnt); // src: client.dll:0x074420
extern void ScreenEffect_OnCallback();                           // src: client.dll:0x7f6450

class C_EnvScreenEffect : public C_BaseEntity {
public:
    C_EnvScreenEffect() {
        ScreenEffectDelegate_t del;
        del.m_pfnCallback = &ScreenEffect_OnCallback;
        m_flDuration = 0.0f;
        m_nType = 0;
        del.m_pObj = ScreenEffect_GetDelegateTarget(this);
        g_pScreenEffectMgr->RegisterEffect(0, &del, g_pScreenEffectCtx, 0);
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    float m_flDuration; // +0x4d8
    int32_t m_nType;    // +0x4dc
};
static_assert(sizeof(C_EnvScreenEffect) == 0x4e0, "C_EnvScreenEffect size");

// ---- 17. C_LocalTempEntity (0x311ad0, 288 B, sizeof 0x958) ----
class C_LocalTempEntity : public C_BaseAnimating, public C_SpriteRenderer {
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

// ---- 18. C_DAC_Wearable (0x6327f0, 293 B, sizeof 0xc30) ----
class C_DAC_Wearable : public C_EconWearable {
public:
    C_DAC_Wearable() {
        m_fZDelta = 0.0f;
        m_nCombinerFlags = 0;
        m_pMatOverrideA = nullptr;
        m_pMatOverrideB = nullptr;
        m_pMatOverrideD = nullptr;
        m_nOwnerRank = 1;
        m_bOwnerModelChanged = false;
        m_bIsGeneratingEconItem = false;
        m_bIsItemVisibleOnGeneratedEntity = false;
        m_pMatOverrideC = nullptr;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    bool m_bOwnerModelChanged;              // +0xbf8
    bool m_bIsGeneratingEconItem;           // +0xbf9
    bool m_bIsItemVisibleOnGeneratedEntity; // +0xbfa
    uint8_t m_AlignBFB;                     // +0xbfb
    float m_fZDelta;                        // +0xbfc
    uint32_t m_nCombinerFlags;              // +0xc00
    uint32_t m_AlignC04;                    // +0xc04
    void* m_pMatOverrideA;                  // +0xc08
    void* m_pMatOverrideB;                  // +0xc10
    void* m_pMatOverrideC;                  // +0xc18
    void* m_pMatOverrideD;                  // +0xc20
    int32_t m_nOwnerRank;                   // +0xc28
    int32_t m_AlignC2C;                     // +0xc2c
};
static_assert(sizeof(C_DAC_Wearable) == 0xc30, "C_DAC_Wearable size");

// ---- 19. C_GenericFlexCycler (0x30e960, 302 B, sizeof 0x2ad8) ----
struct FlexTestMode_t {
    int32_t m_Value;
    FlexTestMode_t() : m_Value(0) {}
    void Set(int32_t v) {
        if (m_Value != v) {
            m_Value = v;
        }
    }
};
class C_GenericFlexCycler : public C_FlexCycler {
public:
    C_GenericFlexCycler() {
        m_nTestIndex = 0;
        m_poseParameterName = nullptr;
        m_layerSequence = nullptr;
        m_nLayerIndex = 0;
        m_hBaseSequence0 = -1;
        m_hBaseSequence1 = -1;
        m_nTestMode.Set(0);
        m_bDoClientSideAnimation = false;
        m_nBoneOverrideIndex = -1;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    FlexTestMode_t m_nTestMode;       // +0x2a98
    int32_t m_nTestIndex;             // +0x2a9c
    const char* m_poseParameterName;  // +0x2aa0
    bool m_bDoClientSideAnimation;    // +0x2aa8
    uint8_t m_Align2AA9[7];           // +0x2aa9..+0x2ab0
    const char* m_layerSequence;      // +0x2ab0
    int32_t m_nLayerIndex;            // +0x2ab8
    uint8_t m_Align2ABC[12];          // +0x2abc..+0x2ac8
    int32_t m_hBaseSequence0;         // +0x2ac8
    int32_t m_hBaseSequence1;         // +0x2acc
    int32_t m_nBoneOverrideIndex;     // +0x2ad0
    float m_flLastSimTime;            // +0x2ad4
};
static_assert(offsetof(C_GenericFlexCycler, m_nTestMode) == 0x2a98, "C_GenericFlexCycler::m_nTestMode");
static_assert(offsetof(C_GenericFlexCycler, m_poseParameterName) == 0x2aa0, "C_GenericFlexCycler::m_poseParameterName");
static_assert(offsetof(C_GenericFlexCycler, m_bDoClientSideAnimation) == 0x2aa8, "C_GenericFlexCycler::m_bDoClientSideAnimation");
static_assert(offsetof(C_GenericFlexCycler, m_nBoneOverrideIndex) == 0x2ad0, "C_GenericFlexCycler::m_nBoneOverrideIndex");
static_assert(sizeof(C_GenericFlexCycler) == 0x2ad8, "C_GenericFlexCycler size");

// ---- 20. C_GenericFlexCyclerAlias_cycler (0x84e1f0, 302 B, sizeof 0x2ad8) ----
class C_GenericFlexCyclerAlias_cycler : public C_GenericFlexCycler {
public:
    C_GenericFlexCyclerAlias_cycler() {}
    CSchemaClassBinding* Schema_DynamicBinding() override;
};
static_assert(sizeof(C_GenericFlexCyclerAlias_cycler) == 0x2ad8, "C_GenericFlexCyclerAlias_cycler size");

// ---- Explicit template instantiations ----
template void* SchemaVirtualClassOps<C_DynamicPropClientside>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DOTA_LightInfo>(int, void*, const void*);
template void* SchemaVirtualClassOps<CPointOffScreenIndicatorUi>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_FlexCycler>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EconWearable>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_TFWearableItem>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvWindClientside>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvWind>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DAC_ChallengeMapClaim>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvProjectedTexture>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DAC_ChallengeMapChallenge>(int, void*, const void*);
template void* SchemaVirtualClassOps<CInfoWorldLayer>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_ServerRagdollAttached>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DACBoardBuddy>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_PhysPropClientside>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_EnvScreenEffect>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_LocalTempEntity>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_DAC_Wearable>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_GenericFlexCycler>(int, void*, const void*);
template void* SchemaVirtualClassOps<C_GenericFlexCyclerAlias_cycler>(int, void*, const void*);
