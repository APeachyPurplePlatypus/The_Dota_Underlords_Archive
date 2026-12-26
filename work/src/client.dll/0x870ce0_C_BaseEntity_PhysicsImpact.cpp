// src: RTTI (.?AVC_BaseEntity@@ in client.dll);
//      public Source SDK game/shared/physics_main_shared.cpp (C_BaseEntity::PhysicsImpact);
//      public Source SDK public/cmodel.h (cplane_t at CGameTrace +0x24) and Source 2 public/gametrace.h (CGameTrace 0xb8);
//      g_TouchTrace at client.dll:0x10bee00.
//      Uses entity_common.h + mathlib_types.h directly because frozen client_entities.h declares slots 122-124 (StartTouch/Touch/EndTouch) without parameters.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/entity_common.h"
#include "source2/mathlib_types.h"

class CPhysSurfaceProperties;
class CHitBox;
typedef void* HPhysicsBody;
typedef void* HPhysicsShape;

struct cplane_t {
    Vector normal;      // +0x00
    float dist;         // +0x0c
    uint8_t type;       // +0x10
    uint8_t signbits;   // +0x11
    uint8_t m_nByte12;  // +0x12
    uint8_t m_nByte13;  // +0x13
};
static_assert(sizeof(cplane_t) == 0x14, "cplane_t size");

struct RnCollisionAttr_t {
    uint64_t m_nInteractsAs;          // +0x00
    uint64_t m_nInteractsWith;        // +0x08
    uint64_t m_nInteractsExclude;     // +0x10
    uint32_t m_nEntityId;             // +0x18
    uint16_t m_nHierarchyId;          // +0x1c
    uint8_t m_nCollisionGroup;        // +0x1e
    uint8_t m_nCollisionFunctionMask; // +0x1f
};
static_assert(sizeof(RnCollisionAttr_t) == 0x20, "RnCollisionAttr_t size");

class CGameTrace {
public:
    Vector m_vStartPos;                                 // +0x00
    Vector m_vEndPos;                                   // +0x0c
    Vector m_vHitPoint;                                 // +0x18
    cplane_t m_Plane;                                   // +0x24
    float m_flFraction;                                 // +0x38
    uint64_t m_nContents;                               // +0x40
    bool m_bStartInSolid;                               // +0x48
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x50
    CEntityInstance* m_pEnt;                            // +0x58
    const CHitBox* m_pHitbox;                           // +0x60
    HPhysicsBody m_hBody;                               // +0x68
    HPhysicsShape m_hShape;                             // +0x70
    RnCollisionAttr_t m_ShapeAttributes;                // +0x78
    Vector m_vBodyOrigin;                               // +0x98
    Vector m_vBodyAngles;                               // +0xa4
    int32_t m_nTriangle;                                // +0xb0
    int16_t m_nHitboxBoneIndex;                         // +0xb4
    uint16_t m_nRayFlags;                               // +0xb6
};
static_assert(offsetof(CGameTrace, m_Plane) == 0x24, "CGameTrace::m_Plane");
static_assert(offsetof(CGameTrace, m_flFraction) == 0x38, "CGameTrace::m_flFraction");
static_assert(offsetof(CGameTrace, m_ShapeAttributes) == 0x78, "CGameTrace::m_ShapeAttributes");
static_assert(offsetof(CGameTrace, m_nTriangle) == 0xb0, "CGameTrace::m_nTriangle");
static_assert(sizeof(CGameTrace) == 0xb8, "CGameTrace size");

class C_BaseEntity : public CEntityInstance {
public:
    virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013();
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021();
    virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025();
    virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045();
    virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057();
    virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061();
    virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065();
    virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073();
    virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v080(); virtual void v081();
    virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual void v098(); virtual void v099(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117();
    virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121();
    virtual void StartTouch(C_BaseEntity* pOther); // slot 122 (+0x3d0)
    virtual void Touch(C_BaseEntity* pOther);      // slot 123 (+0x3d8)
    virtual void EndTouch(C_BaseEntity* pOther);   // slot 124 (+0x3e0)

    void PhysicsImpact(C_BaseEntity* other, const CGameTrace& trace);
};

extern CGameTrace g_TouchTrace; // src: client.dll:0x10bee00

static inline bool IsEntityMarkedForDeletion(const C_BaseEntity* pEntity) {
    return static_cast<bool>((pEntity->m_pEntity->m_flags >> 9) & 1u);
}

// client.dll:0x870ce0 (652 B)
void C_BaseEntity::PhysicsImpact(C_BaseEntity* other, const CGameTrace& trace) {
    if (!other)
        return;

    if (IsEntityMarkedForDeletion(this) || IsEntityMarkedForDeletion(other))
        return;

    g_TouchTrace = trace;

    if (!IsEntityMarkedForDeletion(this) && !IsEntityMarkedForDeletion(other)) {
        StartTouch(other);
        Touch(other);
    }

    EndTouch(other);
    other->EndTouch(this);
}
