#pragma once
// Standalone Source 2 client particleslib multi-chunk control-point removal, control-point
// offset/angle orientation, and particle manager effect-def cleanup declarations.
// src: RTTI (.?AVCParticleProperty@@, .?AVCParticleMgr@@, .?AVCNewParticleEffect@@ in client.dll);
//      verified against client.dll:0xbc3f40 (306 B, 3ch), 0xbc47f0 (240 B, 3ch),
//      and 0xbc8cc0 (247 B, 3ch, exact-refs).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads mathlib_types.h, particleslib.h, particleslib_prop.h, particleslib_p12.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/particleslib.h"
#include "source2/particleslib_prop.h"
#include "source2/particleslib_p12.h"

extern void SetIdentityMatrix(matrix3x4_t& mat);                                               // src: client.dll:0xadc700
extern void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix);    // src: client.dll:0xad5770

// ---- 1) CParticlePropertyDetach::RemoveControlPoint (client.dll:0xbc3f40, 306 B, 3ch) ----

// src: client.dll:0xbc3f40 (stride 0x58 control point entry with byte-granular dirty flags at +0x02)
struct ParticleControlPointSlot_t {
    int16_t m_nControlPoint;         // +0x00
    uint8_t m_nFlags;                // +0x02
    uint8_t m_nSubFlags;             // +0x03
    int32_t m_nAttachType;           // +0x04
    uint8_t m_nAttachment;           // +0x08
    uint8_t m_nAttachmentFlags;      // +0x09
    uint16_t m_nSubAttachment;       // +0x0a
    int32_t m_nParentControlPoint;   // +0x0c
    Vector m_vControlPointPos;       // +0x10..+0x1c
    matrix3x4_t m_matOffset;         // +0x1c..+0x4c
    uint32_t m_hAttachmentHandle;    // +0x4c
    void* m_pEntity;                 // +0x50
};
static_assert(sizeof(ParticleControlPointSlot_t) == 0x58, "ParticleControlPointSlot_t size");
static_assert(offsetof(ParticleControlPointSlot_t, m_nFlags) == 0x02, "ParticleControlPointSlot_t::m_nFlags");
static_assert(offsetof(ParticleControlPointSlot_t, m_matOffset) == 0x1c, "ParticleControlPointSlot_t::m_matOffset");
static_assert(offsetof(ParticleControlPointSlot_t, m_pEntity) == 0x50, "ParticleControlPointSlot_t::m_pEntity");

struct ParticleControlPointSlotVec_t {
    int32_t m_Size;
    CUtlDirectMemory<ParticleControlPointSlot_t, int32_t> m_Memory;
};
static_assert(sizeof(ParticleControlPointSlotVec_t) == 0x18, "ParticleControlPointSlotVec_t size");

struct ParticleEffectEntrySlot_t {
    ParticleControlPointSlotVec_t m_ControlPoints;
    CNewParticleEffect* m_pParticleEffect;
};
static_assert(sizeof(ParticleEffectEntrySlot_t) == 0x20, "ParticleEffectEntrySlot_t size");

// src: client.dll:0xbc3f40 (306 B, 3ch: 0xbc3f40, 0xbc3f61, 0xbc4068)
class CParticlePropertyDetach {
public:
    void UpdateControlPoints(ParticleEffectEntrySlot_t* pEntry, bool bFlag, int nControlPoint); // src: client.dll:0xbc5080
    void RemoveControlPoint(CNewParticleEffect* pEffect, int nControlPoint);                    // src: client.dll:0xbc3f40 (306 B, 3ch)

    void* m_pOwnerEntity;                                         // +0x00
    IParticlePropertyOwner* m_pOwner;                             // +0x08
    int32_t m_Size;                                               // +0x10
    CUtlDirectMemory<ParticleEffectEntrySlot_t, int32_t> m_Memory;// +0x18
};
static_assert(offsetof(CParticlePropertyDetach, m_Size) == 0x10, "CParticlePropertyDetach::m_Size");

// ---- 2) CParticlePropertyTransform::SetControlPointOffsetAndAngles (client.dll:0xbc47f0, 240 B, 3ch) ----

// src: client.dll:0xbc47f0 (240 B, 3ch: 0xbc47f0, 0xbc4816, 0xbc48d4)
class CParticlePropertyTransform : public CParticleProperty {
public:
    void SetControlPointOffsetAndAngles(
        CNewParticleEffect* pEffect,
        int nControlPoint,
        const Vector& vOffset,
        const QAngle& qAngles
    ); // src: client.dll:0xbc47f0 (240 B, 3ch)
};
static_assert(offsetof(CParticlePropertyTransform, m_ParticleEffects) == 0x10, "CParticlePropertyTransform::m_ParticleEffects");

// ---- 3) CParticleMgrCleanup::RemoveEffectsByDef (client.dll:0xbc8cc0, 247 B, 3ch, exact-refs) ----

// src: client.dll:0xbc8cc0 (particle system definition owner pointer at +0x98)
struct CParticleSystemDefInfo {
    // RULE-EXCEPTION: filler-member, opaque 0x98-byte CParticleSystemDefinition prefix unread by client.dll:0xbc8cc0
    uint8_t m_aDefPrefixOpaque[0x98];
    void* m_pOwnerDef; // +0x98
};
static_assert(offsetof(CParticleSystemDefInfo, m_pOwnerDef) == 0x98, "CParticleSystemDefInfo::m_pOwnerDef");

// src: client.dll:0xbc8cc0 (CParticleCollection GetDef at vtable slot 85, +0x2a8)
class IParticleCollectionDefQuery {
public:
    virtual void CollSlot00() = 0; virtual void CollSlot01() = 0; virtual void CollSlot02() = 0; virtual void CollSlot03() = 0;
    virtual void CollSlot04() = 0; virtual void CollSlot05() = 0; virtual void CollSlot06() = 0; virtual void CollSlot07() = 0;
    virtual void CollSlot08() = 0; virtual void CollSlot09() = 0; virtual void CollSlot10() = 0; virtual void CollSlot11() = 0;
    virtual void CollSlot12() = 0; virtual void CollSlot13() = 0; virtual void CollSlot14() = 0; virtual void CollSlot15() = 0;
    virtual void CollSlot16() = 0; virtual void CollSlot17() = 0; virtual void CollSlot18() = 0; virtual void CollSlot19() = 0;
    virtual void CollSlot20() = 0; virtual void CollSlot21() = 0; virtual void CollSlot22() = 0; virtual void CollSlot23() = 0;
    virtual void CollSlot24() = 0; virtual void CollSlot25() = 0; virtual void CollSlot26() = 0; virtual void CollSlot27() = 0;
    virtual void CollSlot28() = 0; virtual void CollSlot29() = 0; virtual void CollSlot30() = 0; virtual void CollSlot31() = 0;
    virtual void CollSlot32() = 0; virtual void CollSlot33() = 0; virtual void CollSlot34() = 0; virtual void CollSlot35() = 0;
    virtual void CollSlot36() = 0; virtual void CollSlot37() = 0; virtual void CollSlot38() = 0; virtual void CollSlot39() = 0;
    virtual void CollSlot40() = 0; virtual void CollSlot41() = 0; virtual void CollSlot42() = 0; virtual void CollSlot43() = 0;
    virtual void CollSlot44() = 0; virtual void CollSlot45() = 0; virtual void CollSlot46() = 0; virtual void CollSlot47() = 0;
    virtual void CollSlot48() = 0; virtual void CollSlot49() = 0; virtual void CollSlot50() = 0; virtual void CollSlot51() = 0;
    virtual void CollSlot52() = 0; virtual void CollSlot53() = 0; virtual void CollSlot54() = 0; virtual void CollSlot55() = 0;
    virtual void CollSlot56() = 0; virtual void CollSlot57() = 0; virtual void CollSlot58() = 0; virtual void CollSlot59() = 0;
    virtual void CollSlot60() = 0; virtual void CollSlot61() = 0; virtual void CollSlot62() = 0; virtual void CollSlot63() = 0;
    virtual void CollSlot64() = 0; virtual void CollSlot65() = 0; virtual void CollSlot66() = 0; virtual void CollSlot67() = 0;
    virtual void CollSlot68() = 0; virtual void CollSlot69() = 0; virtual void CollSlot70() = 0; virtual void CollSlot71() = 0;
    virtual void CollSlot72() = 0; virtual void CollSlot73() = 0; virtual void CollSlot74() = 0; virtual void CollSlot75() = 0;
    virtual void CollSlot76() = 0; virtual void CollSlot77() = 0; virtual void CollSlot78() = 0; virtual void CollSlot79() = 0;
    virtual void CollSlot80() = 0; virtual void CollSlot81() = 0; virtual void CollSlot82() = 0; virtual void CollSlot83() = 0;
    virtual void CollSlot84() = 0;
    virtual CParticleSystemDefInfo* GetDef() = 0; // slot 85 (+0x2a8)
};

// src: client.dll:0xbc8cc0 (intrusive doubly-linked CNewParticleEffect list node, Release at slot 6 +0x30)
class CParticleEffectListNode {
public:
    virtual void EffectSlot0() = 0;
    virtual void EffectSlot1() = 0;
    virtual void EffectSlot2() = 0;
    virtual void EffectSlot3() = 0;
    virtual void EffectSlot4() = 0;
    virtual void EffectSlot5() = 0;
    virtual void ReleaseEffect() = 0; // slot 6 (+0x30)

    void* m_pReserved08;                     // +0x08
    CParticleEffectListNode* m_pNext;        // +0x10
    CParticleEffectListNode* m_pPrev;        // +0x18
    IParticleCollectionDefQuery* m_pColl;    // +0x20

    CParticleSystemDefInfo* GetDef() {
        return m_pColl ? m_pColl->GetDef() : nullptr;
    }
};
static_assert(offsetof(CParticleEffectListNode, m_pNext) == 0x10, "CParticleEffectListNode::m_pNext");
static_assert(offsetof(CParticleEffectListNode, m_pPrev) == 0x18, "CParticleEffectListNode::m_pPrev");
static_assert(offsetof(CParticleEffectListNode, m_pColl) == 0x20, "CParticleEffectListNode::m_pColl");

// src: client.dll:0xbc8cc0 (CParticleMgr host callback at +0x08, slot 7 +0x38)
class IParticleMgrRemoveListener {
public:
    virtual void HostSlot0() = 0;
    virtual void HostSlot1() = 0;
    virtual void HostSlot2() = 0;
    virtual void HostSlot3() = 0;
    virtual void HostSlot4() = 0;
    virtual void HostSlot5() = 0;
    virtual void HostSlot6() = 0;
    virtual void OnEffectRemoved(CParticleEffectListNode* pEffect) = 0; // slot 7 (+0x38)
};

// src: client.dll:0xbc8cc0 (247 B, 3ch, exact-refs: 0xbc8cc0, 0xbc8ce2, 0xbc8da7)
class CParticleMgrCleanup {
public:
    void* m_pInterfacePtr;                     // +0x00
    IParticleMgrRemoveListener* m_pListener;   // +0x08
    void* m_pStateFlags10;                     // +0x10
    CParticleEffectListNode* m_pFirstEffect;   // +0x18

    void RemoveEffectsByDef(void* pDef); // src: client.dll:0xbc8cc0 (247 B, 3ch, exact-refs)
};
static_assert(offsetof(CParticleMgrCleanup, m_pListener) == 0x08, "CParticleMgrCleanup::m_pListener");
static_assert(offsetof(CParticleMgrCleanup, m_pFirstEffect) == 0x18, "CParticleMgrCleanup::m_pFirstEffect");
