// src: RTTI .?AVC_AI_BaseNPC@@, client.dll:0x2fc6e0 (327 B)
//      SchemaVirtualClassOps<C_AI_BaseNPC>
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"

class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyStub();
    uint8_t m_aBody[0x898 - 0x48];
};
class IBoneTransformOverride { public: virtual void BoneTransformStub(); };

class C_BaseCombatCharacter {
public:
    C_BaseCombatCharacter(); // src: client.dll:0x7c0790
    virtual void* Schema_DynamicBinding();
    virtual ~C_BaseCombatCharacter();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_BaseCombatCharacter) == 0x38, "C_BaseCombatCharacter size");

class C_BaseCombatCharacterMI
    : public C_BaseCombatCharacter
    , public IPredictionCopyable
    , public IParticlePropertyOuter
    , public IBoneTransformOverride
{
public:
    uint64_t m_aBaseTail[(0xba8 - 0x8a0) / 8];
};
static_assert(sizeof(C_BaseCombatCharacterMI) == 0xba8, "C_BaseCombatCharacterMI size");

class C_AI_BaseNPC : public C_BaseCombatCharacterMI {
public:
    float m_flTempRagdollTransitionTime; // +0xba8
    uint32_t m_nRagdollPadBAC;           // +0xbac
    uint32_t m_nRagdollPadBB0;           // +0xbb0
    uint32_t m_nRagdollPadBB4;           // +0xbb4
    uint64_t m_RagdollTransformA;        // +0xbb8
    uint64_t m_RagdollTransformB;        // +0xbc0
    uint32_t m_TransitionTransformA;     // +0xbc8
    uint32_t m_nAlignBCC;
    uint64_t m_TransitionTransformB;     // +0xbd0
    uint64_t m_TransitionTransformC;     // +0xbd8
    uint32_t m_NPCState;                 // +0xbe0
    float m_flTimePingEffect;            // +0xbe4
    int32_t m_iDeathPose;                // +0xbe8
    int32_t m_iDeathFrame;               // +0xbec
    int32_t m_iSpeedModRadius;           // +0xbf0
    int32_t m_iSpeedModSpeed;            // +0xbf4
    bool m_bPerformAvoidance;            // +0xbf8
    bool m_bIsMoving;                    // +0xbf9
    uint16_t m_wAlignBFA;
    float m_flStunUntilTime;             // +0xbfc
    bool m_bFadeCorpse;                  // +0xc00
    bool m_bSpeedModActive;              // +0xc01
    bool m_bImportantRagdoll;            // +0xc02
    uint8_t m_uAlignC03;
    uint32_t m_hServerRagdoll;           // +0xc04
    int8_t m_nFootstepType;              // +0xc08
    bool m_bPoweredRagdoll;              // +0xc09
    uint8_t m_aTailAlign[6];

    C_AI_BaseNPC()
        : m_nRagdollPadBAC(0)
        , m_nRagdollPadBB0(0)
        , m_RagdollTransformA(0)
        , m_RagdollTransformB(0)
        , m_TransitionTransformA(0)
        , m_TransitionTransformB(0)
        , m_TransitionTransformC(0)
        , m_NPCState(0)
        , m_flTimePingEffect(0.0f)
        , m_iDeathPose(0)
        , m_iDeathFrame(0)
        , m_iSpeedModRadius(0)
        , m_iSpeedModSpeed(0)
        , m_bPerformAvoidance(false)
        , m_bIsMoving(false)
        , m_flStunUntilTime(0.0f)
        , m_bFadeCorpse(false)
        , m_bSpeedModActive(false)
        , m_bImportantRagdoll(false)
        , m_hServerRagdoll(0xffffffffu)
        , m_nFootstepType(0)
        , m_bPoweredRagdoll(false)
    {
        m_aBody[0x4c9 - 0x48] = 1;
    }
};
static_assert(sizeof(C_AI_BaseNPC) == 0xc10, "C_AI_BaseNPC size");

template void* SchemaVirtualClassOps<C_AI_BaseNPC>(int, void*, const void*);
